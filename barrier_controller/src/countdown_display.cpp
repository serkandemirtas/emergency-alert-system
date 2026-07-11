#include "countdown_display.h"

void countdownReset(TM1637Display &d1, TM1637Display &d2) {
  d1.showNumberDec(0);
  d2.showNumberDec(0);
}

void countdownStart(TM1637Display &d1, TM1637Display &d2, CountdownState &state,
                     unsigned long now, int startSeconds) {
  state.secondsLeft = startSeconds;
  state.lastTickMs = now;
  d1.showNumberDec(state.secondsLeft);
  d2.showNumberDec(state.secondsLeft);
}

void countdownTick(TM1637Display &d1, TM1637Display &d2, CountdownState &state, unsigned long now) {
  if (state.secondsLeft <= 0) return;
  if (now - state.lastTickMs < 1000) return;

  state.lastTickMs = now;
  state.secondsLeft--;
  d1.showNumberDec(state.secondsLeft);
  d2.showNumberDec(state.secondsLeft);
}
