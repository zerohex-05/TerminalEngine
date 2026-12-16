#pragma once

// Libraries
#include <GL/gl.h>
#include <vector>

namespace terminal::graphics {
  // Classes
  class Shader {
  public:
    GLuint id_;
    const char* name_;

    /// Creates a new Shader Program
    /// - `name` -> Name for the shader (ex: triangle)
    /// - `vert_file` -> File path for the Vertex Shader
    /// - `frag_file` -> File path for the Fragment Shader
    Shader(const char* name, const char* vert_file, const char* frag_file);
    ~Shader();

    /// Makes this shader program current
    void Enable();
  };

  /// All shaders that are active
  inline std::vector<Shader*> all_shaders;
  /// GL ID of the active shader
  inline unsigned active_shader;

  /// Enables a shader based on it's name
  /// - `name` -> Name of the shader to enable
  void EnableShader(const char* name);
}
