#pragma once

#include <Arduino.h>

// All mutable runtime state for the vehicle transmitter, grouped so
// modules can share it without a pile of loose globals.
struct VehicleState {
  bool gpsEnabled  = false;
  bool emergencyActive = false;
  bool broadcastEnabled = false; // true once armed to transmit over radio
  char selectedVehicle = 'I';    // 'A' ambulance, 'P' police, 'I' fire truck

  bool screenDrawn = false;
  char previousSelectedVehicle = 'X';

  int buttonStep = 0;
  bool lastButtonState = HIGH;
  unsigned long lastButtonPressMs = 0;

  unsigned long lastRadioSendMs = 0;
  unsigned long lastAnimMs = 0;
  bool animFrame = false;
};

// Forces the idle screen to redraw on the next loop iteration
// (call after changing selectedVehicle outside of the button handler).
inline void requestScreenRedraw(VehicleState &state) {
  state.screenDrawn = false;
  state.previousSelectedVehicle = 'X';
}
