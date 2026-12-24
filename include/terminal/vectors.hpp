#pragma once

// Libraries
#include <glm/glm.hpp>

namespace terminal {
  // Structures
  typedef struct Vector2 {
    /// Coordinates
    float x,y;

    /// Creates a zero'd out Vec2
    Vector2();
    /// Creates a Vec2 with set coords
    Vector2(float x, float y);

    Vector2 operator+(Vector2 b);
    Vector2 operator*(float b);
    void operator+=(Vector2 b);
    void operator*=(float b);
  } Vector2;
  typedef struct Vector3{
    /// Coordinates
    float x,y,z;
  
    /// Creates a zero'd out Vec3
    Vector3();
    /// Creates a Vec3 with set coords
    Vector3(float x, float y, float z);
    /// Creates a Vec3 from GLM Vec3
    Vector3(glm::vec3 value);
  
    Vector3 operator+(Vector3 b);
    Vector3 operator-(Vector3 b);
    Vector3 operator*(float b);
    Vector3 operator/(float b);
    void operator+=(Vector3 b);
    void operator*=(float b);
  } Vector3;

  typedef struct Transform {
    Transform();
    
    Vector3 position, rotation, scale;
    Vector3 forward, right;
  } Transform;

  /// Gets the magnitude of a Vec2
  float Magnitude(Vector2 value);
  /// Normalizes a Vec2
  Vector2 Normalize(Vector2 value);
  /// Gets the magnitude of a Vec3
  float Magnitude(Vector3 value);
  /// Gets the distance of a Vec3
  float Distance(Vector3 a, Vector3 b);
  /// Clamps the magnitude of a Vec3
  Vector3 ClampMagnitude(Vector3 value, float max);
  /// Normalizes a Vector 3
  Vector3 Normalize(Vector3 value);
  /// Gives the lookat direction for a Vector3
  Vector3 LookAt(Vector3 a, Vector3 b);
  /// Returns a Vector Cross-Product
  Vector3 Cross(Vector3 a, Vector3 b);
  /// Performs LERP for a Vector3
  Vector3 Lerp(Vector3 a, Vector3 b, float t);
  /// Resolves a Transform
  /// - `a` -> The transform to operate on
  /// - `orientation` -> The direction to base forward and right on
  void Resolve(Transform* a, Vector3 orientation);
  /// Converts a Terminal Vec3 to a GLM Vec3
  glm::vec3 to_glm(Vector3 a);
}
