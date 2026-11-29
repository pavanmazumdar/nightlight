#include <array>
#include <cstddef>

#include "check.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr std::array<Input, 4> kLog = {{
    {.right = true},
    {.right = true, .a = true},
    {.up = true, .b = true, .x = true},
    {},
}};

void replays_of_same_seed_and_inputs_are_equal() {
  const auto s = replay(42, kLog);
  CHECK(s.tick == kLog.size());
  CHECK(s == replay(42, kLog));
}

void changing_any_one_input_changes_the_state() {
  for (std::size_t i = 0; i < kLog.size(); ++i) {
    auto changed = kLog;
    changed[i].left = !changed[i].left;
    CHECK(!(replay(42, kLog) == replay(42, changed)));
  }
}

void input_order_matters() {
  const std::array<Input, 2> ab = {{{.a = true}, {.b = true}}};
  const std::array<Input, 2> ba = {{{.b = true}, {.a = true}}};
  CHECK(!(replay(42, ab) == replay(42, ba)));
}

void changing_the_seed_changes_the_state() {
  CHECK(!(replay(1, kLog) == replay(2, kLog)));
}

}  // namespace

int main() {
  replays_of_same_seed_and_inputs_are_equal();
  changing_any_one_input_changes_the_state();
  input_order_matters();
  changing_the_seed_changes_the_state();
}
