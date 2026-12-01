#pragma once

#include <cstdint>

// Which frame each sprite shows. Shared by shells; reads state the core already exposes.
namespace nightlight {

enum class HeroPose : std::uint8_t { Idle, Run, Jump, Fall, Land, Hurt };
enum class Loop : std::uint8_t { HeroIdle, HeroRun, DinoWalk, CoinSpin };
enum class AnimSpeed : std::uint8_t { Normal, Calm };

inline constexpr int kLandTicks = 6;  // 0.1 s

// Frame index, from 0, of a looping animation with `count` frames at 60 ticks/s.
constexpr int loop_frame(Loop loop, AnimSpeed speed, std::uint64_t tick, int count) {
  constexpr int kFramesPerMinute[2][4] = {{120, 720, 360, 480}, {75, 600, 240, 360}};
  if (count < 1) return 0;
  const int rate = kFramesPerMinute[static_cast<int>(speed)][static_cast<int>(loop)];
  return static_cast<int>(tick * static_cast<std::uint64_t>(rate) / 3600 % static_cast<std::uint64_t>(count));
}

struct HeroView {
  bool on_ground = false;
  float vy = 0;          // positive is down
  int invulnerable = 0;  // rises on the tick a hit lands
  bool left = false, right = false, moving = false;
};

struct HeroAnim {
  HeroPose pose = HeroPose::Idle;
  bool facing_right = true;

  // Call once per tick, after the core's update.
  constexpr void step(const HeroView& v) {
    if (v.left != v.right) facing_right = v.right;
    if (v.invulnerable > invulnerable_) hurt_ = true;
    else if (v.on_ground || v.invulnerable == 0) hurt_ = false;  // shown until landing
    invulnerable_ = v.invulnerable;

    if (v.on_ground && airborne_) land_ = kLandTicks;
    else if (land_ > 0) --land_;
    airborne_ = !v.on_ground;

    pose = hurt_         ? HeroPose::Hurt
           : airborne_   ? (v.vy < 0 ? HeroPose::Jump : HeroPose::Fall)
           : land_ > 0   ? HeroPose::Land
           : v.moving    ? HeroPose::Run
                         : HeroPose::Idle;
  }

 private:
  int invulnerable_ = 0;
  int land_ = 0;
  bool hurt_ = false;
  bool airborne_ = false;
};

}  // namespace nightlight
