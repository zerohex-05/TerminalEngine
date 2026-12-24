#include <glad/glad.h>

// Header
#include <terminal/graphics/model.hpp>
using namespace terminal::graphics;

// Libraries
#include <terminal/assets.hpp>
#include <SDL3/SDL_log.h>

// Constructors
Model::Model(const char* path) {
  std::string file = terminal::LoadFile(path);
}
Model::~Model() {
}

// Functions
void Model::Draw() {
}
