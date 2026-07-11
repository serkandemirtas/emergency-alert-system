#pragma once

#include <Arduino.h>
#include "vehicle_state.h"

// Blocking startup/reset menu: lets the operator pick GPS vs manual
// (Bluetooth) mode over `bluetooth`, then, if GPS mode was chosen,
// waits for a satellite fix (polling `gpsSerial`). Resets the relevant
// parts of `state` on entry. Can be re-entered via the 'R' command
// while waiting for a GPS fix.
void runModeMenu(VehicleState &state, Stream &bluetooth, Stream &gpsSerial);
