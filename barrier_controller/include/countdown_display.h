#pragma once

#include <TM1637Display.h>

struct CountdownState {
  int secondsLeft = 0;
  unsigned long lastTickMs = 0;
};

// Blanks both displays to 0 (normal/idle mode).
void countdownReset(TM1637Display &d1, TM1637Display &d2);

// Starts (or restarts) the countdown at `startSeconds` on both displays.
void countdownStart(TM1637Display &d1, TM1637Display &d2, CountdownState &state,
                     unsigned long now, int startSeconds);

// Decrements the countdown once per second while seconds remain.
// Call every loop iteration while the emergency state is active.
void countdownTick(TM1637Display &d1, TM1637Display &d2, CountdownState &state, unsigned long now);
