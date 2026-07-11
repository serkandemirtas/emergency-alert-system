#include "barrier_control.h"

void barrierUpdate(Servo &servo, BarrierState &state, unsigned long now) {
  if (state.currentAngle == state.targetAngle) return;

  unsigned long stepIntervalMs = (state.currentAngle > state.targetAngle) ? 8 : 25;
  if (now - state.lastStepMs < stepIntervalMs) return;

  state.lastStepMs = now;
  if (state.currentAngle < state.targetAngle) state.currentAngle++;
  else                                        state.currentAngle--;
  servo.write(state.currentAngle);
}
