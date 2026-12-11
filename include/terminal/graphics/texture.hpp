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
    Texture(const char* path);
    ~Texture();

    // Functions
    void enable();
  };
}
