// Define once
#pragma once

// Modules
#include "vectors.hpp"

// Namespace
namespace Terminal {
  class Camera {
  public:
    // Variables
    /// Camera's position
    Vector3 position;
    /// Camera's orientation
    Vector3 orientation;
    /// Camera's FOV
    float fov;
    
    // Constructors
    /// Creates a new camera
    Camera();
    ~Camera();
    
    // Functions
    /// Sets the given camera as current
    void enable();
  };
}
