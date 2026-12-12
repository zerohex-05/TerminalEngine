// Define once
#pragma once

// Libraries
#include <glm/glm.hpp>

// Namespace
namespace Terminal {
  // Structures
  typedef struct Vector2 {
    // Variables
    /// Coordinates
    float x,y;

    // Constructors
    /// Creates a zero'd out Vec2
    Vector2();
    /// Creates a Vec2 with set coords
    Vector2(float x, float y);

    // Functions
    Vector2 operator+(Vector2 b);
    Vector2 operator*(float b);
    void operator+=(Vector2 b);
    void operator*=(float b);
  } Vector2;
  typedef struct Vector3{
    // Variables
    /// Coordinates
    float x,y,z;
  
    // Constructors
    /// Creates a zero'd out Vec3
    Vector3();
    /// Creates a Vec3 with set coords
    Vector3(float x, float y, float z);
    /// Creates a Vec3 from GLM Vec3
    Vector3(glm::vec3 value);
  
    // Functions
    Vector3 operator+(Vector3 b);
    Vector3 operator-(Vector3 b);
    Vector3 operator*(float b);
    Vector3 operator/(float b);
    void operator+=(Vector3 b);
    void operator*=(float b);
  } Vector3;

  // Functions
  /// Gets the magnitude of a Vec2
  float magnitude(Vector2 value);
  /// Normalizes a Vec2
  Vector2 normalize(Vector2 value);
  /// Gets the magnitude of a Vec3
  float magnitude(Vector3 value);
  /// Gets the distance of a Vec3
  float distance(Vector3 a, Vector3 b);
  /// Clamps the magnitude of a Vec3
  Vector3 clamp_magnitude(Vector3 value, float max);
  /// Normalizes a Vector 3
  Vector3 normalize(Vector3 value);
  /// Gives the lookat direction for a Vector3
  Vector3 look_at(Vector3 a, Vector3 b);
  /// Returns a Vector Cross-Product
  Vector3 cross(Vector3 a, Vector3 b);
  /// Performs LERP for a Vector3
  Vector3 lerp(Vector3 a, Vector3 b, float t);
  /// Converts a Terminal Vec3 to a GLM Vec3
  glm::vec3 to_glm(Vector3 a);
}
