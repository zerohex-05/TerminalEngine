#pragma once

// Libraries
#include <GL/gl.h>

namespace terminal::graphics {
  class VertexArrayObject {
  private:
    GLuint id_;

  public:
    /// Creates a Vertex Array Object
    VertexArrayObject();
    /// Destroys a Vertex Array Object
    ~VertexArrayObject();

    /// Adds a new pointer (ex: verticies, colors, normals, etc)
    /// - `index` -> Index 0 means vertex, 1 means colors, etc.
    /// - `size` -> How many array indexes does it take up?
    /// - `stride` -> How many array indexes do we need to skip before we reach the next instance of this
    /// - `offset` -> From the start of the array, how many indexes do we need to skip
    void AddPointer(GLuint index, GLuint size, GLuint stride, GLuint offset);
    /// Enables the VAO
    void Enable();
  };
  class VertexBufferObject {
  private:
    GLuint id_;

  public:
    /// Creates a Vertex Buffer Object
    VertexBufferObject();
    /// Destroys a Vertex Buffer Object
    ~VertexBufferObject();

    /// Sets the data for the VBO
    /// - `data` -> The data (as an array)
    /// - `size` -> Use sizeof(array)
    void SetData(void* data, GLsizeiptr size);
    /// Enables the use of the VBO
    void Enable();
  };
  class ElementBufferObject {
    GLuint id_;

  public:
    /// Creates an Element Buffer Object
    ElementBufferObject();
    /// Destroys an Element Buffer Object
    ~ElementBufferObject();

    // Functions
    /// Sets the data for the EBO
    /// - `data` -> The data (as an array)
    /// - `size` -> Use sizeof(array)
    void SetData(void* data, GLsizeiptr size);
    /// Enables the use of the EBO
    void Enable();
  };
}
