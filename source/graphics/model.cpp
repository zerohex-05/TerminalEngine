// GLAD
#include <glad/glad.h>

// Header
#include <terminal/graphics/model.hpp>

// Namespace
using namespace Terminal::Graphics;

// Modules
#include <terminal/assets.hpp>
#include <terminal/graphics/buffers.hpp>
#include <terminal/graphics/shader.hpp>

// Libraries
#include <SDL3/SDL_log.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <syoyo/tiny_gltf_v3.h>
#include <string>
#include <vector>
#include <stb/stb_image.h>

// Constants
#define RAD2DEG 57.29578f

// Structures
struct AttrView { const uint8_t* base; uint32_t stride; };

// Functions (Helpers)
const tg3_accessor* find_accessor(const tg3_model& model, const tg3_primitive& prim, const char* semantic) {
  for (uint32_t i = 0; i < prim.attributes_count; i++) {
    const tg3_str_int_pair& p = prim.attributes[i];
    if (p.key.len == (uint32_t)strlen(semantic)
      && memcmp(p.key.data, semantic, p.key.len) == 0) {
      return &model.accessors[p.value];
    }
  }
  return nullptr;
}
static uint32_t comp_size(uint32_t ct) {
  switch (ct) {
    case TG3_COMPONENT_TYPE_BYTE:
    case TG3_COMPONENT_TYPE_UNSIGNED_BYTE: return 1;
    case TG3_COMPONENT_TYPE_SHORT:
    case TG3_COMPONENT_TYPE_UNSIGNED_SHORT: return 2;
    default: return 4;
  };
}
AttrView attr_view(const tg3_model& m, const tg3_accessor& a) {
  const tg3_buffer_view& bv = m.buffer_views[a.buffer_view];
  uint32_t n = (a.type == TG3_TYPE_VEC3 ? 3 : a.type == TG3_TYPE_VEC2 ? 2 : 4);
  return { m.buffers[bv.buffer].data.data + bv.byte_offset + a.byte_offset,
    bv.byte_stride ? bv.byte_stride : comp_size(a.component_type) * n
  };
}

// Constructors
Model::Model(const char* path) : position(), scale(1.0f, 1.0f, 1.0f) {
  std::string file = Terminal::load_file(path);
  
  tg3_parse_options opts;
  tg3_error_stack errors;
  tg3_model model;

  tg3_parse_options_init(&opts);
  tg3_error_stack_init(&errors);

  tg3_error_code err = tg3_parse_auto(
    &model, &errors,
    reinterpret_cast<const uint8_t*>(file.data()),
    static_cast<uint64_t>(file.size()),
    "", 0,
    &opts);
  if (err != TG3_OK) {
    for (uint32_t i = 0; i < errors.count; i++) {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "GLTF Error: [%d] %s\n",
                   (int)errors.entries[i].severity,
                   errors.entries[i].message ? errors.entries[i].message : "(null)"
                 );
    }

    tg3_model_free(&model);
    tg3_error_stack_free(&errors);
    return;
  }

  this->textures.assign(model.images_count, nullptr);
  for (uint32_t k = 0; k < model.images_count; ++k) {
    const tg3_image& im = model.images[k];
    if (im.buffer_view < 0) continue;
    const tg3_buffer_view& bv = model.buffer_views[im.buffer_view];
    const uint8_t* enc = model.buffers[bv.buffer].data.data + bv.byte_offset;
    stbi_set_flip_vertically_on_load(false);
    int w,h,c;
    unsigned char* px = stbi_load_from_memory(
      enc, (int)bv.byte_length, &w, &h, &c, 4
    );
    if (!px) {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "STB failed to load image %u (%.*s)\n",
        k, (int)im.mime_type.len, im.mime_type.data
      );
      continue;
    }
    textures[k] = new Texture(px, w, h, 4);
    stbi_image_free(px);
  }
  
  std::vector<float> verts;
  std::vector<uint32_t> indicies;
  uint32_t vbase = 0;

  for (uint32_t i = 0; i < model.meshes_count; i++) {
    const tg3_mesh* mesh = &model.meshes[i];
    for (uint32_t x = 0; x < mesh->primitives_count; x++) {
      const tg3_primitive* prim = &mesh->primitives[x];
      const tg3_accessor* pos = find_accessor(model, *prim, "POSITION");
      if (!pos) continue;
      
      const tg3_accessor* nrm = find_accessor(model, *prim, "NORMAL");
      const tg3_accessor* uv = find_accessor(model, *prim, "TEXCOORD_0");

      AttrView pv = attr_view(model, *pos);
      AttrView nv = nrm ? attr_view(model, *nrm) : AttrView{nullptr, 0};
      AttrView tv = uv ? attr_view(model, *uv) : AttrView{nullptr, 0};

      verts.reserve(pos->count * 11);
      for (uint64_t v = 0; v < pos->count; ++v) {
        const float* p = reinterpret_cast<const float*>(pv.base + v * pv.stride);
        verts.push_back(p[0]); verts.push_back(p[1]); verts.push_back(p[2]); // Vertex
        verts.push_back(1.0f); verts.push_back(1.0f); verts.push_back(1.0f); // Color
        if (uv) {
          const float* t = reinterpret_cast<const float*>(tv.base + v * tv.stride);
          verts.push_back(t[0]); verts.push_back(t[1]); // UV
        } else {
          verts.push_back(0.0f); verts.push_back(0.0f);
        }
        if (nrm) {
          const float* n = reinterpret_cast<const float*>(nv.base + v * nv.stride);
          verts.push_back(n[0]); verts.push_back(n[1]); verts.push_back(n[2]); // Normal
        } else {
          verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f); // Normal
        }
      }

      uint32_t draw_offset = (uint32_t)indicies.size();
      if (prim->indices >= 0) {
        const tg3_accessor& ia = model.accessors[prim->indices];
        const tg3_buffer_view& ibv = model.buffer_views[ia.buffer_view];
        const uint8_t* ib = model.buffers[ibv.buffer].data.data + ibv.byte_offset + ia.byte_offset;
        uint32_t istride = comp_size(ia.component_type);

        for (uint64_t k = 0; k < ia.count; ++k) {
          uint32_t idx = (ia.component_type == TG3_COMPONENT_TYPE_UNSIGNED_SHORT)
            ? *reinterpret_cast<const uint16_t*>(ib + k * istride)
            : *reinterpret_cast<const uint32_t*>(ib + k * istride);
          indicies.push_back(vbase + idx);
        }
      } else {
        for (uint64_t v = 0; v < pos->count; v++)
          indicies.push_back(vbase + (uint32_t)v);
      }

      Texture* texture = nullptr;
      if (prim->material >= 0) {
        int32_t ti = model.materials[prim->material]
          .pbr_metallic_roughness.base_color_texture.index;
        if (ti >= 0) {
          int32_t src = model.textures[ti].source;
          if (src >= 0 && src < (int32_t)this->textures.size())
            texture = this->textures[src];
        }
      }

      const tg3_texture_info& bct = model.materials[prim->material]
        .pbr_metallic_roughness.base_color_texture;
      SDL_Log("prim %u: mat=%d tex=%d tex_coord=%d | uv type=%d comp=%d n=%llu",
        x, prim->material, bct.index, bct.tex_coord,
        uv ? uv->type : -1, uv ? uv->component_type : -1,
        (unsigned long long)(uv ? uv->count : 0));

      this->submeshes.push_back({
        draw_offset,
        (uint32_t)indicies.size() - draw_offset,
        texture
      });

      vbase += (uint32_t)pos->count;
    }
  }

  this->array.enable();
  this->vbo.enable();
  this->vbo.set_data(verts.data(), verts.size() * sizeof(float));
  this->ebo.enable();
  this->ebo.set_data(indicies.data(), indicies.size() * sizeof(uint32_t));

  this->array.add_pointer(0, 3, 11, 0);
  this->array.add_pointer(1, 3, 11, 3);
  this->array.add_pointer(2, 2, 11, 6);
  this->array.add_pointer(3, 3, 11, 8);

  glBindVertexArray(0);

  tg3_model_free(&model);
  tg3_error_stack_free(&errors);

  this->model_uni = glGetUniformLocation(active_shader, "cam_model");
}
Model::~Model() {
  for (Texture* t : this->textures) delete t;
}

// Functions
void Model::draw() {
  glm::mat4 model(1.0f);
  model = glm::translate(model, to_glm(this->position));
  model = glm::rotate(model, this->rotation.x / RAD2DEG, glm::vec3(1,0,0));
  model = glm::rotate(model, -this->rotation.y / RAD2DEG, glm::vec3(0,1,0));
  model = glm::rotate(model, this->rotation.z / RAD2DEG, glm::vec3(0,0,1));
  model = glm::scale(model, to_glm(this->scale));
    glUniformMatrix4fv(
    this->model_uni, 1, GL_FALSE, glm::value_ptr(model)
  );

  this->array.enable();
  for (const SubMesh& s : this->submeshes) {
    if (s.texture) s.texture->enable();
    glDrawElements(GL_TRIANGLES, s.count, GL_UNSIGNED_INT, (void*)(s.offset * sizeof(uint32_t)));
  }
}
