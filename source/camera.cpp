#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif

// GLAD
#include <glad/glad.h>

// Header
#include <terminal/camera.hpp>

// Namespace
using namespace Terminal;

// Modules
#include <terminal/engine.hpp>
#include <terminal/graphics/shader.hpp>

// Libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Constructors
Camera::Camera() {
  this->position = Vector3(0,0,0);
  this->orientation = Vector3(0,0,0);
  this->fov = 90;
}
Camera::~Camera() { }

// Functions
void Camera::enable() {
  glm::vec3 eye = to_glm(position);
  float pitch = glm::clamp(orientation.x, -89.0f, 89.0f);
  glm::mat4 rot = glm::rotate(glm::rotate(glm::mat4(1.0f),
    glm::radians(orientation.y), glm::vec3(0,1,0)),
    glm::radians(pitch), glm::vec3(1,0,0)
  );
  rot = glm::rotate(rot, glm::radians(orientation.y), glm::vec3(0,1,0));
  rot = glm::rotate(rot, glm::radians(orientation.x), glm::vec3(1,0,0));
  glm::vec3 fwd = glm::normalize(glm::vec3(rot * glm::vec4(0,0,-1,0)));
  glm::vec3 up = glm::normalize(glm::vec3(rot * glm::vec4(0,1,0,0)));
  glm::vec3 center = eye + fwd;
  glm::mat4 view = glm::lookAt(eye, center, up);
  glm::mat4 proj = glm::perspective(glm::radians(this->fov),
    (float)Engine::window_size.x / (float)Engine::window_size.y,
    0.1f, 100.0f
  );

  for (unsigned i = 0; i < Terminal::Graphics::all_shaders.size(); i++) {
    Terminal::Graphics::all_shaders[i]->enable();
    glUniformMatrix4fv(
      glGetUniformLocation(Terminal::Graphics::all_shaders[i]->id, "cam_matrix"),
      1, GL_FALSE, glm::value_ptr(proj * view)
    );
  }
}
