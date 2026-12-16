#pragma once

// Libraries
#include <string>

namespace terminal {
  /// Loads a file from a path as a string
  /// - `path` -> File path to the file
  std::string LoadFile(const char* path);
}
