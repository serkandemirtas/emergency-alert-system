#pragma once

#include <Arduino.h>

// Normal-mode cycle: 0 = K1 green/K2 red, 1 = K1 yellow/K2 red,
// 2 = K1 red/K2 green, 3 = K1 red/K2 yellow, then back to 0.
struct TrafficLightState {
  int currentState = 0;
  unsigned long stateStartMs = 0;
  bool transitioning = false;
  unsigned long transitionStartMs = 0;
};

void allLightsOff();

// Applies the light pattern for a fixed state (no fading).
void applyState(int state);

// How long a given state lasts before starting its transition out.
unsigned long stateDuration(int state);

// Cross-fades from the outgoing lights into `nextState`'s lights;
// `elapsed` is ms into the transition (0..TRANSITION_DURATION_MS).
void applyTransition(int nextState, unsigned long elapsed);

// Advances the normal (non-emergency) cycle. Call every loop
// iteration while no emergency is active.
void updateNormalCycle(TrafficLightState &tl, unsigned long now);

// Resets the cycle to state 0 (K1 green / K2 red) immediately.
void resetCycleToState0(TrafficLightState &tl, unsigned long now);

// Fixed pattern used while an emergency vehicle has priority.
void applyEmergencyLights();
