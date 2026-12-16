#include <glad/glad.h>

// Header
#include <terminal/graphics/shader.hpp>
using namespace terminal::graphics;

// Libraries
#include <terminal/assets.hpp>
#include <SDL3/SDL_log.h>
#include <cstring>

// Constructors
Shader::Shader(const char* name, const char* vert_file, const char* frag_file) {
  name_ = name;

  int success;
  char info[512];

  std::string vert_src = terminal::LoadFile(vert_file);
  std::string frag_src = terminal::LoadFile(frag_file);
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
    glGetShaderInfoLog(frag_shader, 512, NULL, info);
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to compile shader %s\n", info);
    throw 1;
  }

  id_ = glCreateProgram();
  glAttachShader(id_, vert_shader);
  glAttachShader(id_, frag_shader);
  glLinkProgram(id_);
  glDeleteShader(vert_shader);
  glDeleteShader(frag_shader);

  glGetProgramiv(id_, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(id_, 512, NULL, info);
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to link program %s\n", info);
    throw 1;
  }

  Enable();
  all_shaders.push_back(this);
}
Shader::~Shader() {
  for (unsigned i = 0; i < all_shaders.size(); i++) {
    if (strcmp(name_, all_shaders[i]->name_) != 0) continue;
    all_shaders.erase(all_shaders.begin() + i);
  }

  if (active_shader == id_) {
    active_shader = 0;
    glUseProgram(0);
  }
  glDeleteProgram(id_);
}

// Functions (Classes)
void Shader::Enable() {
  active_shader = id_;
  glUseProgram(id_);
}

// Functions
void terminal::graphics::EnableShader(const char* name) {
  for (unsigned i = 0; i < all_shaders.size(); i++) {
    if (strcmp(name, all_shaders[i]->name_) != 0) continue;    
    all_shaders[i]->Enable();
  }
}
