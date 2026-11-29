#pragma once

#include <cstdint>

namespace nightlight {

// Turns elapsed wall time into whole fixed ticks. A stall is clamped to max_ticks so the
// game drops time instead of spiraling.
class FixedTimestep {
 public:
  constexpr FixedTimestep(std::uint64_t tick_ns, int max_ticks)
      : tick_ns_(tick_ns), max_ns_(tick_ns * static_cast<std::uint64_t>(max_ticks)) {}

  // Ticks to run now, given nanoseconds elapsed since the last call.
  constexpr int advance(std::uint64_t elapsed_ns) {
    acc_ += elapsed_ns;
    if (acc_ > max_ns_) acc_ = max_ns_;
    const auto n = static_cast<int>(acc_ / tick_ns_);
    acc_ -= static_cast<std::uint64_t>(n) * tick_ns_;
    return n;
  }

 private:
  std::uint64_t tick_ns_, max_ns_, acc_ = 0;
};

}  // namespace nightlight
