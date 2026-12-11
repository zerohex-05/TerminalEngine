// Define once
#pragma once

// Libraries
#include <GL/gl.h>
#include <vector>

// Namespace
namespace Terminal::Graphics {
  // Classes
  class Shader {
  public:
    // Variables
    GLuint id;
    const char* name;

    // Constructors
    /// Creates a new Shader Program
    /// - `name` -> Name for the shader (ex: triangle)
    /// - `vert_file` -> File path for the Vertex Shader
    /// - `frag_file` -> File path for the Fragment Shader
    Shader(const char* name, const char* vert_file, const char* frag_file);
    ~Shader();

    // Functions
    /// Makes this shader program current
    void enable();
  };

  // Variables
  /// All shaders that are active
  static std::vector<Shader*> all_shaders;
  /// GL ID of the active shader
  static unsigned active_shader;

  // Functions
  /// Enables a shader based on it's name
  /// - `name` -> Name of the shader to enable
  void enable_shader(const char* name);
}
