// Define once
#pragma once

// Modules
#include "model.hpp"

// Libraries
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <ozz/animation/runtime/animation.h>
#include <ozz/animation/runtime/skeleton.h>
#include <ozz/animation/runtime/sampling_job.h>
#include <ozz/animation/runtime/local_to_model_job.h>
#include <ozz/base/maths/soa_transform.h>
#include <ozz/base/memory/unique_ptr.h>
#include <ozz/base/span.h>

// Namespace
namespace Terminal::Graphics {
  class Skeletal : public Model {
  private:
    // Variables
    ozz::unique_ptr<ozz::animation::Skeleton> skeleton;
    std::vector<ozz::unique_ptr<ozz::animation::Animation>> animations;
    ozz::animation::SamplingJob::Context sampling_context;
    std::vector<ozz::math::SoaTransform> locals;
    std::vector<ozz::math::Float4x4> models, inverse_bind;
    std::vector<float> bone_palette;
    glm::mat4 inverse_mesh = glm::mat4(1.0f);
    std::vector<int> joint_of_node;
    GLuint bone_uni = (GLuint)-1;
    GLuint skinned_uni = (GLuint)-1;
    unsigned current_anim = 0;
    float anim_time = 0.0f;

  public:
    // Variables

    // Constructors
    /// Creates a new Skeletal Model
    /// * `path` -> Path to the skeletal model (GLTF)
    explicit Skeletal(const char* path);
    ~Skeletal() override;

    // Functions
    /// Selects an animation to play on the model
    /// - `index` - The anim index to play
    void set_animation(unsigned index);
    /// Updates the skeletal mesh
    void update();
    /// Draws the model
    void draw() override;
  };
}
