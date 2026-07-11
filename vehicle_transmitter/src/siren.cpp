#include <Arduino.h>
#include "siren.h"
#include "config.h"

void sirenStop() {
  noTone(SIREN_PIN);
  digitalWrite(SIREN_PIN, LOW);
}

void sirenUpdate(char selectedVehicle, SirenState &state, unsigned long now) {
  if (selectedVehicle == 'A') {
    if (now - state.lastToneChangeMs >= 500) {
      state.lastToneChangeMs = now;
      state.toneHigh = !state.toneHigh;
      tone(SIREN_PIN, state.toneHigh ? 700 : 900);
    }
  } else if (selectedVehicle == 'P') {
    if (now - state.lastToneChangeMs >= 6) { // fast wail sweep
      state.lastToneChangeMs = now;
      state.policeFrequencyHz += 20;
      if (state.policeFrequencyHz > 1600) state.policeFrequencyHz = 600;
      tone(SIREN_PIN, state.policeFrequencyHz);
    }
  } else if (selectedVehicle == 'I') {
    if (now - state.lastToneChangeMs >= 800) {
      state.lastToneChangeMs = now;
      state.toneHigh = !state.toneHigh;
      tone(SIREN_PIN, state.toneHigh ? 470 : 630);
    }
  }
}
