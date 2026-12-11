// GLAD
#include <glad/glad.h>

// Header
#include <terminal/graphics/shader.hpp>

// Modules
#include <terminal/assets.hpp>

// Libraries
#include <SDL3/SDL_log.h>

// Namespace
using namespace Terminal::Graphics;

// Variables
std::vector<Shader> shaders;
unsigned active_shader;

// Constructors
Shader::Shader(const char* name, const char* vert_file, const char* frag_file) {
  this->name = name;

  int success;
  char info[512];

  std::string vert_src = Terminal::load_file(vert_file);
  std::string frag_src = Terminal::load_file(frag_file);
  const char* vert_code = vert_src.c_str();
  const char* frag_code = frag_src.c_str();
  
  GLuint vert_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vert_shader, 1, &vert_code, NULL);
  glCompileShader(vert_shader);
  glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vert_shader, 512, NULL, info);
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to compile shader %s\n", info);
    throw 1;
  }

  GLuint frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(frag_shader, 1, &frag_code, NULL);
  glCompileShader(frag_shader);
  glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vert_shader, 512, NULL, info);
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to compile shader %s\n", info);
    throw 1;
  }

  this->id = glCreateProgram();
  glAttachShader(this->id, vert_shader);
  glAttachShader(this->id, frag_shader);
  glLinkProgram(this->id);
  glDeleteShader(vert_shader);
  glDeleteShader(frag_shader);

  this->enable();
  Terminal::Graphics::all_shaders.push_back(this);
}
Shader::~Shader() {
  for (unsigned i = 0; i < Terminal::Graphics::all_shaders.size(); i++) {
    if (Terminal::Graphics::all_shaders[i] == nullptr) {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Tried accessing invalid address (segfault recovery)");
      continue;
    }
    if (name != Terminal::Graphics::all_shaders[i]->name) continue;

    Terminal::Graphics::all_shaders.erase(Terminal::Graphics::all_shaders.begin() + i);
  }

  if (Terminal::Graphics::active_shader == this->id) {
    Terminal::Graphics::active_shader = 0;
    glUseProgram(0);
  }
  glDeleteProgram(this->id);
}

// Functions (Classes)
void Shader::enable() {
  Terminal::Graphics::active_shader = this->id;
  glUseProgram(this->id);
}

// Functions
void Terminal::Graphics::enable_shader(const char* name) {
  for (unsigned i = 0; i < Terminal::Graphics::all_shaders.size(); i++) {
    if (Terminal::Graphics::all_shaders[i] == nullptr) {
      SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Tried accessing invalid address (segfault recovery)");
      continue;
    }
    if (name != Terminal::Graphics::all_shaders[i]->name) continue;
    Terminal::Graphics::all_shaders[Terminal::Graphics::active_shader]->enable();
  }
}
