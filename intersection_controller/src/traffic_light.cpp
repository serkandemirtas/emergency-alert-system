#include "traffic_light.h"
#include "config.h"

void allLightsOff() {
  digitalWrite(K1_RED, LOW); digitalWrite(K1_YELLOW, LOW); digitalWrite(K1_GREEN, LOW);
  digitalWrite(K2_RED, LOW); digitalWrite(K2_YELLOW, LOW); digitalWrite(K2_GREEN, LOW);
}

void applyState(int state) {
  allLightsOff();
  switch (state) {
    case 0: digitalWrite(K1_GREEN,  HIGH); digitalWrite(K2_RED,    HIGH); break;
    case 1: digitalWrite(K1_YELLOW, HIGH); digitalWrite(K2_RED,    HIGH); break;
    case 2: digitalWrite(K1_RED,    HIGH); digitalWrite(K2_GREEN,  HIGH); break;
    case 3: digitalWrite(K1_RED,    HIGH); digitalWrite(K2_YELLOW, HIGH); break;
  }
}

unsigned long stateDuration(int state) {
  return (state == 1 || state == 3) ? YELLOW_DURATION_MS : GREEN_DURATION_MS;
}

void applyTransition(int nextState, unsigned long elapsed) {
  float t = constrain((float)elapsed / TRANSITION_DURATION_MS, 0.0, 1.0);
  int fadingOutValue = (int)(255 * (1.0 - t));
  int fadingInValue   = (int)(255 * t);
  switch (nextState) {
    case 0: analogWrite(K1_YELLOW, fadingOutValue); analogWrite(K1_GREEN,  fadingInValue); digitalWrite(K2_RED, HIGH); break;
    case 1: analogWrite(K1_GREEN,  fadingOutValue); analogWrite(K1_YELLOW, fadingInValue); digitalWrite(K2_RED, HIGH); break;
    case 2: analogWrite(K2_YELLOW, fadingOutValue); analogWrite(K2_GREEN,  fadingInValue); digitalWrite(K1_RED, HIGH); break;
    case 3: analogWrite(K2_GREEN,  fadingOutValue); analogWrite(K2_YELLOW, fadingInValue); digitalWrite(K1_RED, HIGH); break;
  }
}

void updateNormalCycle(TrafficLightState &tl, unsigned long now) {
  unsigned long elapsed = now - tl.stateStartMs;
  if (!tl.transitioning && (elapsed + TRANSITION_DURATION_MS >= stateDuration(tl.currentState))) {
    tl.transitionStartMs = now;
    tl.transitioning = true;
  }
  if (tl.transitioning) {
    int nextState = (tl.currentState + 1) % 4;
    unsigned long transitionElapsed = now - tl.transitionStartMs;
    applyTransition(nextState, transitionElapsed);
    if (transitionElapsed >= TRANSITION_DURATION_MS) {
      tl.currentState = nextState;
      applyState(tl.currentState);
      tl.stateStartMs = now;
      tl.transitioning = false;
    }
  }
}

void resetCycleToState0(TrafficLightState &tl, unsigned long now) {
  tl.currentState = 0;
  tl.transitioning = false;
  applyState(0);
  tl.stateStartMs = now;
}

void applyEmergencyLights() {
  allLightsOff();
  digitalWrite(K1_GREEN, HIGH);
  digitalWrite(K2_RED, HIGH);
}
