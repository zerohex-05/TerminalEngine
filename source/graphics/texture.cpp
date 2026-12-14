// GLAD
#include <glad/glad.h>

// Header
#include <terminal/graphics/texture.hpp>

// Modules
#include <terminal/assets.hpp>
#include <terminal/graphics/shader.hpp>

// Libraries
#include <string>
#include <SDL3/SDL_log.h>
#include <stb/stb_image.h>

// Namespace
using namespace Terminal::Graphics;

// Constructors
Texture::Texture(const char* path) {
  std::string tex_src = Terminal::load_file(path);
  int w,h,c;

  stbi_set_flip_vertically_on_load(true);
  unsigned char* bytes = stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(tex_src.data()), tex_src.size(), &w, &h, &c, 4);
  if (!bytes) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Failed to parse image");
    throw 1;
  }

  glGenTextures(1, &id);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w,h, 0, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  
  stbi_image_free(bytes);
  glBindTexture(GL_TEXTURE_2D, 0);

  text_uni = glGetUniformLocation(active_shader, "tex0");
}
Texture::Texture(const uint8_t* pixels, int w, int h, int c) {
  GLenum fmt = (c == 4) ? GL_RGBA : GL_RGB;

  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, pixels);
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);

  text_uni = glGetUniformLocation(active_shader, "tex0");
}
Texture::~Texture() {
  glDeleteTextures(1, &id);
}

// Functions
void Texture::enable() {
  glBindTexture(GL_TEXTURE_2D, id);
  glUniform1i(text_uni, 0);
}
