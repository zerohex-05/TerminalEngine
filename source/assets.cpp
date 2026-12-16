// Header
#include <terminal/assets.hpp>
using namespace terminal;

// Libraries
#include <fstream>
#include <SDL3/SDL_log.h>

// Functions
std::string terminal::LoadFile(const char* path) {
  std::ifstream in(path, std::ios::binary);
  if (in) {
    std::string content;
    in.seekg(0, std::ios::end);
    content.resize(in.tellg());
    in.seekg(0, std::ios::beg);
    in.read(&content[0], content.size());
    in.close();
    return content;
  }

  SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Failed to load file %s\n", path);
  throw 1;
}
