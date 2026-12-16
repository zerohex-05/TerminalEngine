#pragma once

// Libraries
#include "vectors.hpp"

namespace terminal {
  class Camera {
  public:
    /// Camera's position
    Vector3 position_;
    /// Camera's orientation
    Vector3 orientation_;
    /// Camera's FOV
    float fov_;
    
    /// Creates a new camera
    Camera();
    ~Camera();
    
    /// Sets the given camera as current
    void Enable();
  };
}
