#include <glad/glad.h>

// Header
#include <terminal/graphics/buffers.hpp>
using namespace terminal::graphics;

// Libraries
#include <SDL3/SDL_log.h>

// Constructors
VertexArrayObject::VertexArrayObject() {
  glGenVertexArrays(1, &id_);
}
VertexArrayObject::~VertexArrayObject() {
  glDeleteVertexArrays(1, &id_);
}
VertexBufferObject::VertexBufferObject() {
  glGenBuffers(1, &id_);
}
VertexBufferObject::~VertexBufferObject() {
  glDeleteBuffers(1, &id_);
}
ElementBufferObject::ElementBufferObject() {
  glGenBuffers(1, &id_);
}
ElementBufferObject::~ElementBufferObject() {
  glDeleteBuffers(1, &id_);
}

// Functions
void VertexArrayObject::AddPointer(GLuint index, GLuint size, GLuint strid_e, GLuint offset) {
  glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, strid_e * sizeof(float), (void*)(offset * sizeof(float)));
  glEnableVertexAttribArray(index);
}
void VertexArrayObject::Enable() {
  glBindVertexArray(id_);
}
void VertexBufferObject::SetData(void* data, GLsizeiptr size) {
  Enable();
  glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}
void VertexBufferObject::Enable() {
  glBindBuffer(GL_ARRAY_BUFFER, id_);
}
void ElementBufferObject::SetData(void* data, GLsizeiptr size) {
  Enable();
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}
void ElementBufferObject::Enable() {
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_);
}
