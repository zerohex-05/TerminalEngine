#pragma once

// Libraries
#include <GL/gl.h>

namespace terminal::graphics {
  class Texture {
  private:
    GLuint id_;
    GLuint text_uni_;

  public:
    /// Creates a new texture from a path
    Texture(const char* path);
    /// Creates a new texture from raw data
    Texture(const uint8_t* pixels, int w, int h, int c);
    ~Texture();

    void Enable();
  };
}
