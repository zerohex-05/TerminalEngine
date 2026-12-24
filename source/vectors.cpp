// GLAD
#include <glad/glad.h>

// Header
#include <terminal/vectors.hpp>
using namespace terminal;

// Libraries
#include <numbers>
#include <math.h>
#include <cmath>

// Functions
float t_lerp(float a, float b, float t) {
  return a+t*(b-a);
}

// Constructors
Vector2::Vector2() : x(0), y(0) { }
Vector2::Vector2(float x, float y) : x(x), y(y) { }
Vector3::Vector3() : x(0), y(0), z(0) { }
Vector3::Vector3(float x, float y, float z) : x(x), y(y), z(z) { }
Vector3::Vector3(glm::vec3 value){
  x = value.x; y = value.y; z = value.z;
}
Transform::Transform() {
  position = Vector3();
  rotation = Vector3();
  scale = Vector3(1,1,1);
  forward = Vector3();
  right = Vector3();
}

// Functions (Structures)
Vector2 Vector2::operator+(Vector2 b){
  return Vector2(x + b.x, y + b.y);
}
Vector2 Vector2::operator*(float b){
  return Vector2(x * b, y * b);
}
void Vector2::operator+=(Vector2 b){
  x += b.x; y += b.y;
}
void Vector2::operator*=(float b){
  x *= b; y *= b;
}
Vector3 Vector3::operator+(Vector3 b){
  return Vector3(x + b.x, y + b.y, z + b.z);
}
Vector3 Vector3::operator-(Vector3 b){
  return Vector3(x - b.x, y - b.y, z - b.z);
}
Vector3 Vector3::operator*(float b){
  return Vector3(x * b, y * b, z * b);
}
Vector3 Vector3::operator/(float b){
  return Vector3(x / b, y / b, z / b);
}
void Vector3::operator+=(Vector3 b){
  x += b.x; y += b.y; z += b.z;
}
void Vector3::operator*=(float b){
  x *= b; y *= b; z *= b;
}

// Functions
float terminal::Magnitude(Vector2 value){
  return sqrt(abs(value.x * 2) + abs(value.y * 2));
}
Vector2 terminal::Normalize(Vector2 value){
  float length = sqrt(value.x * value.x + value.y * value.y);
  if (length > 0) {
    float invLength = 1.0f / length;
    return Vector2(value.x * invLength, value.y * invLength);
  } else {
    return Vector2(0, 0);
  }
}
float terminal::Magnitude(Vector3 value){
  return sqrt(abs(value.x * 2) + abs(value.y * 2) + abs(value.z * 2));
}
float terminal::Distance(Vector3 a, Vector3 b){
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  float dz = b.z - a.z;
  return sqrt(dx*dx + dy*dy + dz*dz);
}
Vector3 terminal::ClampMagnitude(Vector3 value, float max){
  Vector3 result = Vector3(
    value.x,
    value.y,
    value.z
  );
  float magnitude = std::sqrt(result.x * result.x + result.y * result.y + result.z * result.z);
  
  if (magnitude > max) {
    float scaleFactor = max / magnitude;
    result.x *= scaleFactor;
    result.y *= scaleFactor;
    result.z *= scaleFactor;
  }
  
  return result;
}
Vector3 terminal::Normalize(Vector3 value){
  float length = sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
  if (length > 0) {
    float invLength = 1.0f / length;
    return Vector3(value.x * invLength, value.y * invLength, value.z * invLength);
  } else {
    return Vector3(0, 0, 0);
  }
}
Vector3 terminal::LookAt(Vector3 a, Vector3 b){
  Vector3 direction = b - a;
  
  // Calculate yaw (left/right rotation)
  float yaw = std::atan2(direction.z, direction.x);
  yaw = yaw * (180.0f / M_PI); // Convert to degrees
  
  // Calculate pitch (up/down rotation)
  float pitch = std::atan2(direction.y, std::sqrt(direction.x * direction.x + direction.z * direction.z));
  pitch = pitch * (180.0f / M_PI); // Convert to degrees
  
  // Calculate roll (tilt rotation)
  float roll = 0.0f; // Assuming no roll is needed
  
  return Vector3(pitch, yaw, roll);
}
Vector3 terminal::Cross(Vector3 a, Vector3 b){
  Vector3 result;
  result.x = a.y * b.z - a.z * b.y;
  result.y = a.z * b.x - a.x * b.z;
  result.z = a.x * b.y - a.y * b.x;
  return result;
}
Vector3 terminal::Lerp(Vector3 a, Vector3 b, float t){
  return Vector3(
    lerp(a.x, b.x, t),
    lerp(a.y, b.y, t),
    lerp(a.z, b.z, t)
  );
}
void terminal::Resolve(Transform* a, Vector3 orientation) {
  const float yaw_rad = orientation.y * std::numbers::pi / 180.0f;
  a->forward = terminal::Vector3(-std::sin(yaw_rad), 0.0f, -std::cos(yaw_rad)); 
  a->right = terminal::Normalize(terminal::Cross(a->forward, terminal::Vector3(0, 1, 0)));
}
glm::vec3 terminal::to_glm(Vector3 a) {
  return glm::vec3(a.x, a.y, a.z);
}
