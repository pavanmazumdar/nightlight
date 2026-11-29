#pragma once

#include <compare>
#include <cstdint>

namespace nightlight {

// Q16.16 fixed-point (ADR-0003). Operations are added as stories need them.
// Arithmetic wraps on overflow (defined and identical on every platform).
class Fixed {
 public:
  constexpr Fixed() = default;

  static constexpr Fixed from_raw(std::int32_t raw) { return Fixed(raw); }
  static constexpr Fixed from_int(std::int32_t n) { return Fixed(wrap(static_cast<std::uint32_t>(n) << 16)); }

  constexpr std::int32_t raw() const { return raw_; }
  constexpr std::int32_t floor() const { return raw_ >> 16; }
  constexpr std::int32_t ceil() const { return (raw_ >> 16) + ((raw_ & 0xFFFF) != 0 ? 1 : 0); }

  constexpr Fixed operator-() const { return Fixed(wrap(0u - bits())); }
  constexpr Fixed operator+(Fixed o) const { return Fixed(wrap(bits() + o.bits())); }
  constexpr Fixed operator-(Fixed o) const { return Fixed(wrap(bits() - o.bits())); }

  friend constexpr auto operator<=>(Fixed, Fixed) = default;

 private:
  explicit constexpr Fixed(std::int32_t raw) : raw_(raw) {}
  constexpr std::uint32_t bits() const { return static_cast<std::uint32_t>(raw_); }
  static constexpr std::int32_t wrap(std::uint32_t v) { return static_cast<std::int32_t>(v); }
  std::int32_t raw_ = 0;
};

}  // namespace nightlight
