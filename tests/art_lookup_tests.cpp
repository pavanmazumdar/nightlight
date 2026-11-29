#include <set>
#include <string>

#include "art_lookup.hpp"
#include "check.hpp"

using namespace nightlight;

namespace {

constexpr const char* kName = "world1_prop_crate_01.png";

void original_wins_over_ai() {
  std::set<std::string> files = {"assets/art/ai/world1_prop_crate_01.png",
                                 "assets/art/original/world1_prop_crate_01.png"};
  auto path = resolve_art("assets/art", kName, [&](const std::string& p) { return files.count(p) > 0; });
  CHECK(path && *path == "assets/art/original/world1_prop_crate_01.png");
}

void falls_back_to_ai() {
  std::set<std::string> files = {"assets/art/ai/world1_prop_crate_01.png"};
  auto path = resolve_art("assets/art", kName, [&](const std::string& p) { return files.count(p) > 0; });
  CHECK(path && *path == "assets/art/ai/world1_prop_crate_01.png");
}

void missing_file_gives_nothing() {
  auto path = resolve_art("assets/art", kName, [](const std::string&) { return false; });
  CHECK(!path);
}

}  // namespace

int main() {
  original_wins_over_ai();
  falls_back_to_ai();
  missing_file_gives_nothing();
}
