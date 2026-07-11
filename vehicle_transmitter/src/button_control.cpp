#include "button_control.h"
#include "config.h"
#include "radio_packet.h"
#include "radio_comm.h"
#include "siren.h"
#include "display.h"

void handleButton(VehicleState &state, RF24 &radio) {
  bool buttonState = digitalRead(BUTTON_PIN);

  // Button pulls to GND (LOW) when pressed; debounce with a 250 ms guard.
  if (buttonState == LOW && state.lastButtonState == HIGH &&
      (millis() - state.lastButtonPressMs > 250)) {
    state.lastButtonPressMs = millis();
    state.buttonStep++;

    if (state.buttonStep == 1) {
      state.selectedVehicle = 'A';
      Serial.println(F("[BUTTON] Step 1: AMBULANCE selected"));
      requestScreenRedraw(state);
    } else if (state.buttonStep == 2) {
      state.selectedVehicle = 'P';
      Serial.println(F("[BUTTON] Step 2: POLICE selected"));
      requestScreenRedraw(state);
    } else if (state.buttonStep == 3) {
      state.broadcastEnabled = true;
      state.emergencyActive = true;
      Serial.println(F("[BUTTON] Step 3: EMERGENCY triggered!"));
    } else if (state.buttonStep >= 4) {
      // 4th press: silence and reset to idle.
      state.buttonStep = 0;
      state.emergencyActive = false;
      state.broadcastEnabled = false;
      sirenStop();
      requestScreenRedraw(state);

      RadioPacket cancelPacket = {0.0, 0.0, 'X'};
      radioSendPacket(radio, cancelPacket);
      Serial.println(F("[BUTTON] Step 4: back to idle mode. Cancel signal sent."));
    }
  }
  state.lastButtonState = buttonState;
}
