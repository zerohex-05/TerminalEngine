// GLAD
#include <glad/glad.h>

// Header
#include <terminal/graphics/buffers.hpp>

// Modules

// Libraries
#include <SDL3/SDL_log.h>

// Namespace
using namespace Terminal::Graphics;

// Constructors
VertexArrayObject::VertexArrayObject() {
  glGenVertexArrays(1, &this->id);
}
VertexArrayObject::~VertexArrayObject() {
  glDeleteVertexArrays(1, &this->id);
}
VertexBufferObject::VertexBufferObject() {
  glGenBuffers(1, &this->id);
}
VertexBufferObject::~VertexBufferObject() {
  glDeleteBuffers(1, &this->id);
}
ElementBufferObject::ElementBufferObject() {
  glGenBuffers(1, &this->id);
}
ElementBufferObject::~ElementBufferObject() {
  glDeleteBuffers(1, &this->id);
}

// Functions
void VertexArrayObject::add_pointer(GLuint index, GLuint size, GLuint stride, GLuint offset) {
  glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(offset * sizeof(float)));
  glEnableVertexAttribArray(index);
}
void VertexArrayObject::enable() {
  glBindVertexArray(this->id);
}
void VertexArrayObject::draw(unsigned points) {
  this->enable();
  glDrawElements(GL_TRIANGLES, points, GL_UNSIGNED_INT, 0);
}
void VertexBufferObject::set_data(void* data, GLsizeiptr size) {
  this->enable();
  glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}
void VertexBufferObject::enable() {
  glBindBuffer(GL_ARRAY_BUFFER, this->id);
}
void ElementBufferObject::set_data(void* data, GLsizeiptr size) {
  this->enable();
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}
void ElementBufferObject::enable() {
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->id);
}
