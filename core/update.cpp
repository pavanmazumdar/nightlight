#include "update.hpp"

namespace nightlight {

void update(GameState& state, const Input& input) noexcept {
  state.input = input;
  state.rng.next();
  ++state.tick;
}

}  // namespace nightlight
