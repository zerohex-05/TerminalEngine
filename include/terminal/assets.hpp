// Define once
#pragma once

// Libraries
#include <string>

namespace Terminal {
  // Functions
  /// Loads a file from a path as a string
  /// - `path` -> File path to the file
  std::string load_file(const char* path);
}
