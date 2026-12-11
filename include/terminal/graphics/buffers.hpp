// Define once
#pragma once

// Libraries
#include <GL/gl.h>

// Namespace
namespace Terminal::Graphics {
  // Classes
  class VertexArrayObject {
  private:
    // Variables
    GLuint id;

  public:
    // Constructors
    /// Creates a Vertex Array Object
    VertexArrayObject();
    /// Destroys a Vertex Array Object
    ~VertexArrayObject();

    // Functions
    /// Adds a new pointer (ex: verticies, colors, normals, etc)
    /// - `index` -> Index 0 means vertex, 1 means colors, etc.
    /// - `size` -> How many array indexes does it take up?
    /// - `stride` -> How many array indexes do we need to skip before we reach the next instance of this
    /// - `offset` -> From the start of the array, how many indexes do we need to skip
    void add_pointer(GLuint index, GLuint size, GLuint stride, GLuint offset);
    /// Enables the VAO
    void enable();
    /// TEMP: this is for debugging
    void draw(unsigned points);
  };
  class VertexBufferObject {
  private:
    // Variables
    GLuint id;

  public:
    // Constructors
    /// Creates a Vertex Buffer Object
    VertexBufferObject();
    /// Destroys a Vertex Buffer Object
    ~VertexBufferObject();

    // Functions
    /// Sets the data for the VBO
    /// - `data` -> The data (as an array)
    /// - `size` -> Use sizeof(array)
    void set_data(void* data, GLsizeiptr size);
    /// Enables the use of the VBO
    void enable();
  };
  class ElementBufferObject {
    // Variables
    GLuint id;

  public:
    // Constructors
    /// Creates an Element Buffer Object
    ElementBufferObject();
    /// Destroys an Element Buffer Object
    ~ElementBufferObject();

    // Functions
    /// Sets the data for the EBO
    /// - `data` -> The data (as an array)
    /// - `size` -> Use sizeof(array)
    void set_data(void* data, GLsizeiptr size);
    /// Enables the use of the EBO
    void enable();
  };
}
