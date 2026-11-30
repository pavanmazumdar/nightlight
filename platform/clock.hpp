#pragma once

// Turns display frames into fixed 60 Hz ticks, and holds the game while paused.
namespace nightlight {

class Clock {
 public:
  static constexpr double kStep = 1.0 / 60.0;
  static constexpr int kMaxTicks = 5;  // after a stall, slow down rather than race to catch up

  constexpr void pause() { paused_ = true; }
  constexpr void resume() { paused_ = false; }
  constexpr bool paused() const { return paused_; }

  // Ticks to run for the frame shown at `now`, in seconds.
  constexpr int advance(double now) {
    if (paused_) {
      started_ = false;  // paused time is not made up
      return 0;
    }
    if (started_) owed_ += now - last_;
    started_ = true;
    last_ = now;
    int ticks = 0;
    for (; ticks < kMaxTicks && owed_ >= kStep - 1e-6; ++ticks) owed_ -= kStep;
    if (ticks == kMaxTicks) owed_ = 0;
    return ticks;
  }

 private:
  double last_ = 0;
  double owed_ = 0;
  bool started_ = false;
  bool paused_ = false;
};

}  // namespace nightlight
