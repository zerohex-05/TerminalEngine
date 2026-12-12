// Define once
#pragma once

// Libraries
#include <GL/gl.h>

// Namespace
namespace Terminal::Graphics {
  class Texture {
  private:
    // Variables
    GLuint id;
    GLuint text_uni;

  public:
    // Constructors
    /// Creates a new texture from a path
    Texture(const char* path);
    /// Creates a new texture from raw data
    Texture(const uint8_t* pixels, int w, int h, int c);
    ~Texture();

    // Functions
    void enable();
  };
}
