#include "check.hpp"
#include "update.hpp"

using namespace nightlight;

namespace {

void rng_is_seeded_and_deterministic() {
  Rng a(1), b(1), c(2);
  for (int i = 0; i < 8; ++i) {
    const auto v = a.next();
    CHECK(v == b.next());
    CHECK(v != c.next());
  }
}

void update_advances_one_tick() {
  GameState s(7);
  update(s, {});
  update(s, {});
  CHECK(s.tick == 2);
}

void update_records_every_button() {
  GameState s(7);
  const Input all{true, true, true, true, true, true, true, true};
  update(s, all);
  CHECK(s.input == all);
  update(s, {});
  CHECK(s.input == Input{});
}

void different_inputs_give_different_input_state() {
  GameState a(7), b(7);
  update(a, {.left = true});
  update(b, {.right = true});
  CHECK(!(a == b));
}

}  // namespace

int main() {
  rng_is_seeded_and_deterministic();
  update_advances_one_tick();
  update_records_every_button();
  different_inputs_give_different_input_state();
}
