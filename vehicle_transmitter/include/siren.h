#pragma once

// Tracks the asynchronous siren rhythm state so `sirenUpdate` can be
// called every loop iteration without blocking (delay-free tone pattern).
struct SirenState {
  unsigned long lastToneChangeMs = 0;
  bool toneHigh = false;
  int policeFrequencyHz = 600;
};

void sirenStop();

// Drives the siren tone pattern for the given vehicle type.
// Must be called repeatedly from loop(); it is non-blocking.
void sirenUpdate(char selectedVehicle, SirenState &state, unsigned long now);
