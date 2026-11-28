#pragma once

namespace nightlight {

struct Input {
  bool up = false;
  bool down = false;
  bool left = false;
  bool right = false;
  bool a = false;
  bool b = false;
  bool x = false;
  bool y = false;

  friend bool operator==(const Input&, const Input&) = default;
};

}  // namespace nightlight
