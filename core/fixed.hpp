#pragma once

#include <cstdint>

namespace nightlight {

// Q16.16 fixed-point (ADR-0003). Operations are added as stories need them.
class Fixed {
 public:
  constexpr Fixed() = default;

  static constexpr Fixed from_raw(std::int32_t raw) { return Fixed(raw); }
  static constexpr Fixed from_int(std::int32_t n) { return Fixed(n * 65536); }

  constexpr std::int32_t raw() const { return raw_; }
  constexpr std::int32_t floor() const { return raw_ >> 16; }
  constexpr std::int32_t ceil() const { return (raw_ + 0xFFFF) >> 16; }

  constexpr Fixed operator-() const { return Fixed(-raw_); }
  constexpr Fixed operator+(Fixed o) const { return Fixed(raw_ + o.raw_); }
  constexpr Fixed operator-(Fixed o) const { return Fixed(raw_ - o.raw_); }

  friend constexpr auto operator<=>(Fixed, Fixed) = default;

 private:
  explicit constexpr Fixed(std::int32_t raw) : raw_(raw) {}
  std::int32_t raw_ = 0;
};

}  // namespace nightlight
