#include <glad/glad.h>

// Header
#include <terminal/graphics/skeletal.hpp>
using namespace terminal::graphics;

// Libraries
#include <terminal/engine.hpp>
#include <terminal/assets.hpp>
#include <terminal/graphics/shader.hpp>
#include "gltf_common.hpp"
#include <cstdint>
#include <SDL3/SDL_log.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <ozz/base/maths/quaternion.h>
#include <ozz/base/maths/transform.h>
#include <ozz/base/maths/vec_float.h>
#include <ozz/animation/offline/raw_skeleton.h>
#include <ozz/animation/offline/raw_animation.h>
#include <ozz/animation/offline/animation_builder.h>
#include <ozz/animation/offline/skeleton_builder.h>
#include <ozz/animation/runtime/local_to_model_job.h>
#include <ozz/animation/runtime/sampling_job.h>
#include <ozz/base/maths/simd_math.h>
#include <ozz/base/span.h>
#include <syoyo/tiny_gltf_v3.h>
#include <stb/stb_image.h>

// Constants
#define RAD2DEG 57.29578f

// Functions (Helpers)
static ozz::math::Transform to_ozz_transform(const tg3_node& n) {
  glm::dvec3 t(0.0), s(0.0);
  glm::dquat r(1.0, 0.0, 0.0, 0.0);

  if (n.has_matrix) {
    const glm::dmat4 m = glm::make_mat4(n.matrix);
    t = glm::dvec3(m[3]);
    s = glm::dvec3(glm::length(glm::dvec3(m[0])),
      glm::length(glm::dvec3(m[1])),
      glm::length(glm::dvec3(m[2])));
    if (glm::determinant(glm::dmat3(m)) < 0.0) s.x = -s.x;
    const glm::dvec3 inv(s.x != 0.0 ? 1.0 / s.x : 0.0,
      s.y != 0.0 ? 1.0 / s.y : 0.0,
      s.z != 0.0 ? 1.0 / s.z : 0.0);
    const glm::dmat3 rot(glm::dvec3(m[0]) * inv.x,
      glm::dvec3(m[1]) * inv.y,
      glm::dvec3(m[2]) * inv.z);
    r = glm::normalize(glm::quat_cast(rot));
  } else {
    t = glm::dvec3(n.translation[0], n.translation[1], n.translation[2]);
    r = glm::normalize(glm::dquat(n.rotation[3], n.rotation[0],
      n.rotation[1], n.rotation[2]));
    s = glm::dvec3(n.scale[0], n.scale[1], n.scale[2]);
  }

  ozz::math::Transform out;
  out.translation = ozz::math::Float3(static_cast<float>(t.x),
    static_cast<float>(t.y),
    static_cast<float>(t.z));
  out.rotation = ozz::math::Quaternion(static_cast<float>(r.x),
    static_cast<float>(r.y),
    static_cast<float>(r.z),
    static_cast<float>(r.w));
  out.scale = ozz::math::Float3(static_cast<float>(s.x),
    static_cast<float>(s.y),
    static_cast<float>(s.z));
  return out;
}
static void build_joint(const tg3_model& model, uint32_t node_index,
  std::vector<int32_t>& joint_of_node, ozz::animation::offline::RawSkeleton::Joint& out,
  int32_t& next_joint) {
  const tg3_node& n = model.nodes[node_index];
  joint_of_node[node_index] = next_joint++;
  out.name = std::string(n.name.data, n.name.len).c_str();
  out.transform = to_ozz_transform(n);
  out.children.resize(n.children_count);
  for (uint32_t c = 0; c < n.children_count; ++c)
    build_joint(model, n.children[c], joint_of_node, out.children[c], next_joint);
}
static int32_t find_skin_root(const tg3_model& model, const tg3_skin& skin) {
  std::vector<int32_t> parent(model.nodes_count, -1);
  for (uint32_t i = 0; i < model.nodes_count; ++i)
    for (uint32_t c = 0; c < model.nodes[i].children_count; ++c)
      parent[model.nodes[i].children[c]] = (int32_t)i;
  int32_t n = skin.joints[0];
  while (parent[n] >= 0) n = parent[n];
  return n;
}
static void emulate_step(auto& keys) {
  for (size_t i = keys.size(); i-- > 1; ) {
    if (keys[i].time <= keys[i-1].time) continue;
    const float t = keys[i].time - 1e-4f;
    if (t <= keys[i-1].time) continue;
    auto copy = keys[i-1];
    copy.time = t;
    keys.insert(keys.begin() + i, copy);
  }
}
static glm::mat4 node_local(const tg3_node& n) {
  if (n.has_matrix) return glm::make_mat4(n.matrix);
  glm::mat4 m(1.0f);
  m = glm::translate(m, glm::vec3((float)n.translation[0],
    (float)n.translation[1], (float)n.translation[2]));
  m *= glm::mat4_cast(glm::quat((float)n.rotation[3], (float)n.rotation[0],
    (float)n.rotation[1], (float)n.rotation[2]));
  m = glm::scale(m, glm::vec3((float)n.scale[0], (float)n.scale[1],
    (float)n.scale[2]));
  return m;
}

// Constructors
Skeletal::Skeletal(const char* path) {
  /*
    This reads a gltf/glb file, then
    parses it with TG3 then hands it
    off to ozz animation.
  */
  
  std::string file = terminal::LoadFile(path);

  tg3_parse_options opts; tg3_parse_options_init(&opts);
  tg3_error_stack errors; tg3_error_stack_init(&errors);
  tg3_model model;

  tg3_error_code err = tg3_parse_auto(&model, &errors,
    reinterpret_cast<const uint8_t*>(file.data()),
    static_cast<uint64_t>(file.size()), "", 0, &opts);
  if (err != TG3_OK) {
    for (uint32_t i = 0; i < errors.count; i++)
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "GLTF Error: %s\n",
        errors.entries[i].message ? errors.entries[i].message : "(null)");
    tg3_model_free(&model); tg3_error_stack_free(&errors);
    return;
  }

  // Joint Mapping
  const tg3_skin& skin = model.skins[0];
  joint_of_node_.assign(model.nodes_count, -1);
  ozz::animation::offline::RawSkeleton raw_skel;
  raw_skel.roots.resize(1);

  int32_t next_joint = 0;
  const int32_t root = skin.skeleton >= 0 ? skin.skeleton : find_skin_root(model, skin);
  build_joint(model, root, joint_of_node_, raw_skel.roots[0], next_joint);
  ozz::animation::offline::SkeletonBuilder skel_builder;
  skeleton_ = skel_builder(raw_skel);
  if (!skeleton_) { SDL_LogError(SDL_LOG_CATEGORY_GPU, "ozz: skeleton rejected"); }

  // Animations
  const uint32_t joint_count = skeleton_ ? skeleton_->num_joints() : 0;
  for (uint32_t a = 0; a < model.animations_count; ++a) {
    const tg3_animation& anim = model.animations[a];
    ozz::animation::offline::RawAnimation raw_anim;
    raw_anim.duration = 0.0f;
    raw_anim.tracks.resize(joint_count);
    for (uint32_t c = 0; c < anim.channels_count; ++c) {
      const tg3_animation_channel& ch = anim.channels[c];
      const int32_t node = ch.target.node;
      if (node < 0 || node >= (int32_t)joint_of_node_.size()) continue;
      const int32_t joint = joint_of_node_[node];
      if (joint < 0) continue;
      const tg3_animation_sampler& s = anim.samplers[ch.sampler];
      const tg3_accessor& time_acc = model.accessors[s.input];
      const tg3_accessor& val_acc  = model.accessors[s.output];
      if (time_acc.buffer_view < 0 || val_acc.buffer_view < 0) continue;
      AccView tv = acc_view(model, time_acc);
      AccView vv = acc_view(model, val_acc);
      const std::string path(ch.target.path.data, ch.target.path.len);
      const bool is_step = (s.interpolation.len == 4 &&
        memcmp(s.interpolation.data, "STEP", 4) == 0);
      const bool is_cubic = (s.interpolation.len == 10 &&
        memcmp(s.interpolation.data, "CUBICSPLINE", 10) == 0);
      uint64_t nkeys = std::min(time_acc.count, val_acc.count);
      for (uint64_t k = 0; k < nkeys; ++k) {
        const uint64_t vi = is_cubic ? (k * 3 + 1) : k;
        if (vi >= val_acc.count) break;
        const float t = read_component(tv.base + k * tv.stride,
          tv.component_type, tv.normalized);
        const uint8_t* v = vv.base + vi * vv.stride;
        if (path == "translation") {
          ozz::animation::offline::RawAnimation::TranslationKey key;
          key.time  = t;
          key.value = read_vec3(v,
            vv.components == 3 ? comp_size(vv.component_type) : 0,
            vv.component_type, vv.normalized);
          raw_anim.tracks[joint].translations.push_back(key);
        } else if (path == "rotation") {
          ozz::animation::offline::RawAnimation::RotationKey key;
          key.time  = t;
          key.value = read_quat(v,
            vv.components == 4 ? comp_size(vv.component_type) : 0,
            vv.component_type, vv.normalized);
          raw_anim.tracks[joint].rotations.push_back(key);
        } else if (path == "scale") {
          ozz::animation::offline::RawAnimation::ScaleKey key;
          key.time  = t;
          key.value = read_vec3(v,
            vv.components == 3 ? comp_size(vv.component_type) : 0,
            vv.component_type, vv.normalized);
          raw_anim.tracks[joint].scales.push_back(key);
        }
        raw_anim.duration = std::max(raw_anim.duration, t);
      }
      if (is_step) {
        emulate_step(raw_anim.tracks[joint].translations);
        emulate_step(raw_anim.tracks[joint].rotations);
        emulate_step(raw_anim.tracks[joint].scales);
      }
    }

    if (raw_anim.duration <= 0.0f) continue;
    if (!raw_anim.Validate()) {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "animation %u is invalid", a);
      continue;
    }
    ozz::animation::offline::AnimationBuilder anim_builder;
    ozz::unique_ptr<ozz::animation::Animation> built = anim_builder(raw_anim);
    if (built) {
      animations_.push_back(std::move(built));
    } else {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "animation %u rejected by ozz", a);
    }
  }

  // Textures
  textures_.assign(model.images_count, nullptr);
  for (uint32_t k = 0; k < model.images_count; ++k) {
    const tg3_image& im = model.images[k];
    if (im.buffer_view < 0) continue;
    const tg3_buffer_view& bv = model.buffer_views[im.buffer_view];
    const uint8_t* enc = model.buffers[bv.buffer].data.data + bv.byte_offset;
    int w, h, c;
    stbi_set_flip_vertically_on_load(false);
    unsigned char* px = stbi_load_from_memory(enc, (int)bv.byte_length, &w, &h, &c, 4);
    if (!px) { SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "stb failed on image %u", k); continue; }
    textures_[k] = new Texture(px, w, h, 4);
    stbi_image_free(px);
  }

  // Skinned verticies
  std::vector<int32_t> ozz_of_gltf_joint(skin.joints_count, 0);
  for (uint32_t j = 0; j < skin.joints_count; ++j) {
    int32_t o = joint_of_node_[skin.joints[j]];
    ozz_of_gltf_joint[j] = (o >= 0) ? o : 0;
  }
  std::vector<float>    verts;
  std::vector<uint32_t> indices;
  uint32_t              vbase = 0;
  for (uint32_t i = 0; i < model.meshes_count; ++i) {
    const tg3_mesh* mesh = &model.meshes[i];
    for (uint32_t x = 0; x < mesh->primitives_count; ++x) {
      const tg3_primitive* prim = &mesh->primitives[x];
      const tg3_accessor* pos = find_accessor(model, *prim, "POSITION");
      if (!pos) continue;
      const tg3_accessor* nrm = find_accessor(model, *prim, "NORMAL");
      const tg3_accessor* uv  = find_accessor(model, *prim, "TEXCOORD_0");
      const tg3_accessor* jnt = find_accessor(model, *prim, "JOINTS_0");
      const tg3_accessor* wgt = find_accessor(model, *prim, "WEIGHTS_0");
      AttrView pv = attr_view(model, *pos);
      AttrView nv = nrm ? attr_view(model, *nrm) : AttrView{nullptr, 0};
      AttrView tv = uv  ? attr_view(model, *uv)  : AttrView{nullptr, 0};
      AttrView jv = jnt ? attr_view(model, *jnt) : AttrView{nullptr, 0};
      AttrView wv = wgt ? attr_view(model, *wgt) : AttrView{nullptr, 0};
      verts.reserve(verts.size() + pos->count * 19);
      for (uint64_t v = 0; v < pos->count; ++v) {
        const float* p = reinterpret_cast<const float*>(pv.base + v * pv.stride);
        verts.push_back(p[0]); verts.push_back(p[1]); verts.push_back(p[2]);
        verts.push_back(1.0f); verts.push_back(1.0f); verts.push_back(1.0f);
        if (uv) {
          const float* t = reinterpret_cast<const float*>(tv.base + v * tv.stride);
          verts.push_back(t[0]); verts.push_back(t[1]);
        } else {
          verts.push_back(0.0f); verts.push_back(0.0f);
        }
        if (nrm) {
          const float* n = reinterpret_cast<const float*>(nv.base + v * nv.stride);
          verts.push_back(n[0]); verts.push_back(n[1]); verts.push_back(n[2]);
        } else {
          verts.push_back(0.0f); verts.push_back(1.0f); verts.push_back(0.0f);
        }
        float j4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float w4[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
        if (jnt && wgt) {
          const uint8_t* jp = jv.base + v * jv.stride;
          const uint8_t* wp = wv.base + v * wv.stride;
          const uint32_t cj = comp_size(jnt->component_type);
          const uint32_t cw = comp_size(wgt->component_type);
          for (int k = 0; k < 4; ++k) {
            uint32_t gj;
            if (jnt->component_type == TG3_COMPONENT_TYPE_UNSIGNED_BYTE) {
              uint8_t b; memcpy(&b, jp + k * cj, 1); gj = b;
            } else {
              uint16_t s; memcpy(&s, jp + k * cj, 2); gj = s;
            }
            j4[k] = (float)((gj < ozz_of_gltf_joint.size()) ? ozz_of_gltf_joint[gj] : 0);
            w4[k] = read_component(wp + k * cw,
              wgt->component_type, wgt->normalized);
          }
          float sum = w4[0] + w4[1] + w4[2] + w4[3];
          if (sum > 1e-5f) {
            w4[0] /= sum; w4[1] /= sum; w4[2] /= sum; w4[3] /= sum;
          } else {
            w4[0] = 1.0f; w4[1] = w4[2] = w4[3] = 0.0f;
          }
        }
        verts.push_back(j4[0]); verts.push_back(j4[1]);
        verts.push_back(j4[2]); verts.push_back(j4[3]);
        verts.push_back(w4[0]); verts.push_back(w4[1]);
        verts.push_back(w4[2]); verts.push_back(w4[3]);
      }
      uint32_t draw_offset = (uint32_t)indices.size();
      if (prim->indices >= 0) {
        const tg3_accessor& ia = model.accessors[prim->indices];
        const tg3_buffer_view& ibv = model.buffer_views[ia.buffer_view];
        const uint8_t* ib = model.buffers[ibv.buffer].data.data
          + ibv.byte_offset + ia.byte_offset;
        uint32_t istride = comp_size(ia.component_type);
        for (uint64_t k = 0; k < ia.count; ++k) {
          uint32_t idx = (ia.component_type == TG3_COMPONENT_TYPE_UNSIGNED_SHORT)
            ? *reinterpret_cast<const uint16_t*>(ib + k * istride)
            : *reinterpret_cast<const uint32_t*>(ib + k * istride);
          indices.push_back(vbase + idx);
        }
      } else {
        for (uint64_t v = 0; v < pos->count; ++v)
          indices.push_back(vbase + (uint32_t)v);
      }
      Texture* tex = nullptr;
      if (prim->material >= 0) {
        int32_t ti = model.materials[prim->material]
          .pbr_metallic_roughness.base_color_texture.index;
        if (ti >= 0) {
          int32_t src = model.textures[ti].source;
          if (src >= 0 && src < (int32_t)textures_.size())
            tex = textures_[src];
        }
      }
      sub_meshes_.push_back({ draw_offset,
        (uint32_t)indices.size() - draw_offset,
        tex });
      vbase += (uint32_t)pos->count;
    }
  }

  inverse_bind_.assign(joint_count, ozz::math::Float4x4::identity());
  if (skin.inverse_bind_matrices >= 0) {
    const tg3_accessor& ia = model.accessors[skin.inverse_bind_matrices];
    AccView iv = acc_view(model, ia);
    for (uint32_t j = 0; j < skin.joints_count; ++j) {
      const float* m = reinterpret_cast<const float*>(iv.base + j * iv.stride);
      ozz::math::Float4x4 ibm;
      for (int c = 0; c < 4; ++c)
        ibm.cols[c] = ozz::math::simd_float4::LoadPtrU(m + c * 4);
      inverse_bind_[ozz_of_gltf_joint[j]] = ibm;
    }
  }
  if (skin.inverse_bind_matrices < 0)
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "skin has NO inverse bind matrices");
  locals_.resize(skeleton_->num_soa_joints());
  models.resize(joint_count);
  bone_palette_.assign(joint_count * 16, 0.0f);
  for (uint32_t j = 0; j < joint_count; ++j) {
    float* m = &bone_palette_[j * 16];
    m[0] = m[5] = m[10] = m[15] = 1.0f;
  }

  // GPU
  array_.Enable();
  vbo_.Enable();
  vbo_.SetData(verts.data(), verts.size() * sizeof(float));
  ebo_.Enable();
  ebo_.SetData(indices.data(), indices.size() * sizeof(uint32_t));
  array_.AddPointer(0, 3, 19, 0);
  array_.AddPointer(1, 3, 19, 3);
  array_.AddPointer(2, 2, 19, 6);
  array_.AddPointer(3, 3, 19, 8);
  array_.AddPointer(4, 4, 19, 11);
  array_.AddPointer(5, 4, 19, 15);
  model_uni_ = glGetUniformLocation(terminal::graphics::active_shader, "cam_model");
  skinned_uni_ = glGetUniformLocation(terminal::graphics::active_shader, "u_skinned");
  bone_uni_ = glGetUniformLocation(terminal::graphics::active_shader, "bones");
  glBindVertexArray(0);

  {
    std::vector<int32_t> parent(model.nodes_count, -1);
    for (uint32_t i = 0; i < model.nodes_count; ++i)
      for (uint32_t c = 0; c < model.nodes[i].children_count; ++c)
        parent[model.nodes[i].children[c]] = (int32_t)i;
    for (uint32_t i = 0; i < model.nodes_count; ++i) {
      const tg3_node& n = model.nodes[i];
      if (n.mesh < 0 || n.skin < 0) continue;
      glm::mat4 g(1.0f);
      for (int32_t cur = (int32_t)i; cur >= 0; cur = parent[cur])
        g = node_local(model.nodes[cur]) * g;
      inverse_mesh_ = glm::inverse(g);
      break;
    }
  }
  
  tg3_model_free(&model);
  tg3_error_stack_free(&errors);
}
Skeletal::~Skeletal() { }

// Functions
void Skeletal::SetAnimation(unsigned index) {
  if (index >= animations_.size()) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Tried to play animation beyond scope");
    return;
  }
  current_anim_ = index;
  anim_time_ = 0.0f;
  sampling_context_.Resize(
    animations_[index]->num_tracks()
  );
}
void Skeletal::Update() {
  if (!skeleton_ || animations_.empty()) return;

  const ozz::animation::Animation* anim = animations_[current_anim_].get();
  const float dur = anim->duration();

  anim_time_ += Engine::time_.delta_time_;
  if (dur > 0.0f) anim_time_ = fmodf(anim_time_, dur);

  ozz::animation::SamplingJob sampling;
  sampling.animation = anim;
  sampling.context = &sampling_context_;
  sampling.ratio = (dur > 0.0f) ? anim_time_ / dur : 0.0f;
  sampling.output = ozz::make_span(locals_);
  if (!sampling.Run()) return;

  ozz::animation::LocalToModelJob ltm;
  ltm.skeleton = skeleton_.get();
  ltm.input = ozz::make_span(locals_);
  ltm.output = ozz::make_span(models);
  if (!ltm.Run()) return;

  for (size_t i = 0; i < models.size(); ++i) {
    const ozz::math::Float4x4 skin_m = models[i] * inverse_bind_[i];
    float* dst = &bone_palette_[i * 16];
    ozz::math::StorePtrU(skin_m.cols[0], dst + 0);
    ozz::math::StorePtrU(skin_m.cols[1], dst + 4);
    ozz::math::StorePtrU(skin_m.cols[2], dst + 8);
    ozz::math::StorePtrU(skin_m.cols[3], dst + 12);
  }
}
void Skeletal::Draw() {
  glm::mat4 model(1.0f);
  
  model = glm::translate(model, to_glm(position_));
  model = glm::rotate(model, rotation_.x / RAD2DEG, glm::vec3(1,0,0));
  model = glm::rotate(model, -rotation_.y / RAD2DEG, glm::vec3(0,1,0));
  model = glm::rotate(model, rotation_.z / RAD2DEG, glm::vec3(0,0,1));
  model = glm::scale(model, to_glm(scale_));
  
  if (model_uni_ != (GLuint)-1)
    glUniformMatrix4fv(model_uni_, 1, GL_FALSE, glm::value_ptr(model));
  if (skinned_uni_ != (GLuint)-1) glUniform1i(skinned_uni_, 1);
  if (bone_uni_ != (GLuint)-1 && !bone_palette_.empty()) {
    glUniformMatrix4fv(bone_uni_, (GLsizei)(bone_palette_.size() / 16),
      GL_FALSE, bone_palette_.data());
  }

  array_.Enable();
  for (const SubMesh& s : sub_meshes_) {
    if (s.texture) s.texture->Enable();
    glDrawElements(GL_TRIANGLES, s.count, GL_UNSIGNED_INT,
      (void*)(s.offset * sizeof(uint32_t)));
  }
  for (GLenum e; (e = glGetError()) != GL_NO_ERROR; )
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "draw err 0x%04X", e);
}
