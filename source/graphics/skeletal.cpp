#include <glad/glad.h>

// Header
#include <terminal/graphics/skeletal.hpp>
using namespace terminal::graphics;

// Libraries
#include <terminal/engine.hpp>
#include <terminal/assets.hpp>
#include <terminal/graphics/shader.hpp>
#include <SDL3/SDL_log.h>

// Constructors
Skeletal::Skeletal(const char* path) : Model(path) { }
Skeletal::~Skeletal() { }

// Functions
void Skeletal::Update() { }
void Skeletal::Draw() { }
