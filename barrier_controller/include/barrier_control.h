#pragma once

#include <Servo.h>

struct BarrierState {
  int currentAngle = 90; // matches SERVO_CLOSED in config.h
  int targetAngle  = 90;
  unsigned long lastStepMs = 0;
};

// Non-blocking servo sweep towards `state.targetAngle`. Opening moves
// faster (8 ms/step) than closing (25 ms/step). Call every loop iteration.
void barrierUpdate(Servo &servo, BarrierState &state, unsigned long now);
