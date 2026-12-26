// Counting and speed rules of the pulse and speed counter. It uses no Arduino code, so it can also
// be tested on a computer.
#pragma once
#include <stdint.h>

namespace pulse {

// Turns the closing and opening of a contact into pulses. A contact chatters when it moves, so a
// closing counts only after the contact was open for a while. How long it stays closed doesn't matter:
// a magnet on a fast shaft passes in a moment.
class Input {
 public:
  void begin(bool closed, uint32_t now) {
    closed_ = closed;
    openedAt_ = now;
    openLong_ = !closed;
  }

  // Call at every change, with the contact as it is now. Returns true for one new pulse.
  bool change(bool closed, uint32_t now, uint32_t pauseMs) {
    const bool wasClosed = closed_;
    closed_ = closed;
    if (!closed) {
      // Also when it was open before: then it closed and opened again before anybody looked.
      openedAt_ = now;
      openLong_ = false;
      return false;
    }
    if (wasClosed) return false;
    const bool good = openLong_ || now - openedAt_ >= pauseMs;
    openLong_ = false;
    return good;
  }

  // Call now and then, so that a pause of many weeks is not mistaken for a short one.
  void look(uint32_t now) {
    if (!closed_ && now - openedAt_ >= 60000) openLong_ = true;
  }

 private:
  bool closed_ = false, openLong_ = true;
  uint32_t openedAt_ = 0;
};

// Counts the pulses, and knows how fast they come and whether the machine runs.
class Log {
 public:
  static constexpr uint32_t kStretchMs = 10000;  // the speed is the mean of about this long

  void pulse(uint32_t now) {
    pulses_++;
    if (seen_) {
      const uint32_t gap = now - lastPulse_;
      // After a standstill the old speed says nothing, so start measuring again.
      const bool fresh = gap > kStretchMs && mean_.pulses && gap / 4 > mean_.ms / mean_.pulses;
      if (gap <= holdMs_) running_ = true;
      if (fresh || gap > holdMs_) {
        mean_ = Stretch();
        start_ = now;
        inStretch_ = 0;
      } else {
        inStretch_++;
        if (now - start_ >= kStretchMs) {
          mean_ = Stretch{inStretch_, now - start_};
          start_ = now;
          inStretch_ = 0;
        }
      }
    } else {
      start_ = now;
      inStretch_ = 0;
      mean_ = Stretch();
    }
    seen_ = true;
    lastPulse_ = now;
  }

  // Has to be called now and then, at least once in some weeks. holdMs: no pulse for longer than
  // this means that the machine stands still.
  void update(uint32_t now, uint32_t holdMs) {
    holdMs_ = holdMs;
    if (seen_ && now - lastPulse_ > holdMs) {
      seen_ = running_ = false;
      mean_ = Stretch();
    }
  }

  uint64_t pulses() const { return pulses_; }
  bool running() const { return running_; }

  // Now, in thousandths of a pulse per minute, 0 at a standstill. When the machine slows down, the
  // wait for the next pulse shows it.
  uint32_t milliPerMinute(uint32_t now) const {
    if (!running_) return 0;
    Stretch s = mean_;
    if (!s.pulses) s = Stretch{inStretch_, lastPulse_ - start_};
    if (!s.pulses) return 0;
    const uint64_t each = static_cast<uint64_t>(s.pulses) * 60000000;
    const uint32_t waited = now - lastPulse_;
    if (static_cast<uint64_t>(waited) * s.pulses > s.ms) return 60000000 / waited;
    return s.ms ? static_cast<uint32_t>(each / s.ms) : 0;
  }

 private:
  struct Stretch {
    uint32_t pulses, ms;
    Stretch(uint32_t p = 0, uint32_t m = 0) : pulses(p), ms(m) {}
  };
  uint64_t pulses_ = 0;
  bool seen_ = false, running_ = false;
  uint32_t lastPulse_ = 0, start_ = 0, inStretch_ = 0, holdMs_ = 300000;
  Stretch mean_;
};

// The radio carries whole numbers of 32 bits, so what is larger stays at the end of the scale.
inline int32_t asReading(int64_t v) { return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : static_cast<int32_t>(v); }

// scale is thousandths of a unit for each pulse.
inline int32_t units(uint64_t pulses, int32_t scale, int32_t offset) {
  const uint64_t most = 9000000000000ULL;  // keeps the product within 64 bits
  if (pulses > most) pulses = most;
  return asReading((static_cast<int64_t>(pulses) * scale) / 1000 + offset);
}
// In hundredths of a unit per minute
inline int32_t rate(uint32_t milliPerMinute, int32_t scale) { return asReading((static_cast<int64_t>(milliPerMinute) * scale + 5000) / 10000); }
// In tenths of a turn per minute
inline int32_t speed(uint32_t milliPerMinute, int32_t pulsesPerTurn) {
  if (pulsesPerTurn < 1) return 0;
  const int64_t part = 100LL * pulsesPerTurn;
  return asReading((milliPerMinute + part / 2) / part);
}

}  // namespace pulse
