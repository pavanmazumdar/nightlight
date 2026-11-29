#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace nightlight {

// Resolves art by file name under `root` (e.g. "assets/art"): original/ wins over ai/.
// `root` has no trailing slash. `exists(path)` is supplied by the shell, so this stays free of
// file system calls. Call at load time and cache the result: it allocates.
template <class Exists>
std::optional<std::string> resolve_art(std::string_view root, std::string_view name,
                                       Exists exists) {
  for (std::string_view dir : {"original", "ai"}) {
    std::string path;
    path.append(root).append("/").append(dir).append("/").append(name);
    if (exists(path)) return path;
  }
  return std::nullopt;
}

}  // namespace nightlight
