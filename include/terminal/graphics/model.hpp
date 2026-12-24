#pragma once

// Libraries
#include "../vectors.hpp"
#include <GL/gl.h>

namespace terminal::graphics {
  class Model {
  public:
    // Constructors
    Model(const char* path);
    virtual ~Model();

    // Functions
    virtual void Draw();
  };
}
