#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif

#include <glad/glad.h>

// Header
#include <terminal/camera.hpp>
using namespace terminal;

// Libraries
#include <terminal/engine.hpp>
#include <terminal/graphics/shader.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Constructors
Camera::Camera() {
  position_ = Vector3(0,0,0);
  orientation_ = Vector3(0,0,0);
  fov_ = 90;
}
Camera::~Camera() { }

// Functions
void Camera::Enable() {
  glm::vec3 eye = to_glm(position_);
  float pitch = glm::clamp(orientation_.x, -89.0f, 89.0f);
  glm::mat4 rot = glm::rotate(glm::rotate(glm::mat4(1.0f),
    glm::radians(orientation_.y), glm::vec3(0,1,0)),
    glm::radians(pitch), glm::vec3(1,0,0)
  );
  rot = glm::rotate(rot, glm::radians(orientation_.y), glm::vec3(0,1,0));
  rot = glm::rotate(rot, glm::radians(orientation_.x), glm::vec3(1,0,0));
  glm::vec3 fwd = glm::normalize(glm::vec3(rot * glm::vec4(0,0,-1,0)));
  glm::vec3 up = glm::normalize(glm::vec3(rot * glm::vec4(0,1,0,0)));
  glm::vec3 center = eye + fwd;
  glm::mat4 view = glm::lookAt(eye, center, up);
  glm::mat4 proj = glm::perspective(glm::radians(fov_),
    (float)Engine::window_size_.x / (float)Engine::window_size_.y,
    0.1f, 100.0f
  );

  for (unsigned i = 0; i < terminal::graphics::all_shaders.size(); i++) {
    terminal::graphics::all_shaders[i]->Enable();
    glUniformMatrix4fv(
      glGetUniformLocation(terminal::graphics::all_shaders[i]->id_, "cam_matrix"),
      1, GL_FALSE, glm::value_ptr(proj * view)
    );
  }
}
