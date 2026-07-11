#pragma once

#include <RF24.h>
#include "vehicle_state.h"

// Debounced 4-step physical button cycle:
//   1st press -> select ambulance
//   2nd press -> select police
//   3rd press -> arm emergency broadcast
//   4th press -> cancel and return to idle (also radios a cancel packet)
void handleButton(VehicleState &state, RF24 &radio);
