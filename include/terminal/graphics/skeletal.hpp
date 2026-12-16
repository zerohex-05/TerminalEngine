#pragma once

// Libraries
#include "model.hpp"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <ozz/animation/runtime/animation.h>
#include <ozz/animation/runtime/skeleton.h>
#include <ozz/animation/runtime/sampling_job.h>
#include <ozz/animation/runtime/local_to_model_job.h>
#include <ozz/base/maths/soa_transform.h>
#include <ozz/base/memory/unique_ptr.h>
#include <ozz/base/span.h>

namespace terminal::graphics {
  class Skeletal : public Model {
  private:
    ozz::unique_ptr<ozz::animation::Skeleton> skeleton_;
    std::vector<ozz::unique_ptr<ozz::animation::Animation>> animations_;
    ozz::animation::SamplingJob::Context sampling_context_;
    std::vector<ozz::math::SoaTransform> locals_;
    std::vector<ozz::math::Float4x4> models, inverse_bind_;
    std::vector<float> bone_palette_;
    glm::mat4 inverse_mesh_ = glm::mat4(1.0f);
    std::vector<int> joint_of_node_;
    GLuint bone_uni_ = (GLuint)-1;
    GLuint skinned_uni_ = (GLuint)-1;
    unsigned current_anim_ = 0;
    float anim_time_ = 0.0f;

  public:
    /// Creates a new Skeletal Model
    /// * `path` -> Path to the skeletal model (GLTF)
    explicit Skeletal(const char* path);
    ~Skeletal() override;

    /// Selects an animation to play on the model
    /// - `index` - The anim index to play
    void SetAnimation(unsigned index);
    /// Updates the skeletal mesh
    void Update();
    /// Draws the model
    void Draw() override;
  };
}
