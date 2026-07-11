// Emergency vehicle transmitter (ambulance / police / fire truck unit).
//
// Reads vehicle mode from a physical button or a Bluetooth link, tracks
// position via GPS (or a fixed fallback position in manual mode), and
// broadcasts a status packet over NRF24L01 to the intersection and
// barrier controllers so they can clear the vehicle's path. Also drives
// a local OLED status screen and a siren.

#include <SPI.h>
#include <RF24.h>
#include <Wire.h>

#include "config.h"
#include "radio_packet.h"
#include "radio_comm.h"
#include "display.h"
#include "siren.h"
#include "gps_handler.h"
#include "mode_menu.h"
#include "button_control.h"
#include "vehicle_state.h"

RF24 radio(CE_PIN, CSN_PIN);
VehicleState state;
SirenState siren;
RadioPacket packet;

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600); // HC-06 Bluetooth (RX2=17, TX2=16)
  Serial3.begin(9600); // GPS module (RX3=15, TX3=14)

  pinMode(SIREN_PIN, OUTPUT);
  digitalWrite(SIREN_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  display.begin();
  radioInit(radio);

  runModeMenu(state, Serial2, Serial3); // run mode selection on boot
}

void loop() {
  if (state.gpsEnabled) {
    gpsPoll(Serial3);

    if (gps.location.isUpdated()) {
      Serial.print(F("[LIVE GPS] Lat: ")); Serial.print(gps.location.lat(), 6);
      Serial.print(F(" | Lng: ")); Serial.print(gps.location.lng(), 6);
      Serial.print(F(" | Speed (km/h): ")); Serial.println(gps.speed.kmph());

      // Autonomous trigger: moving above the threshold arms the broadcast.
      if (gps.speed.kmph() > AUTO_TRIGGER_SPEED_KMPH && !state.emergencyActive) {
        Serial.println(F("\n[AUTO TRIGGER] Vehicle is moving!"));
        Serial.println(F("Broadcast armed and alarm started automatically."));
        state.broadcastEnabled = true;
        state.emergencyActive = true;
      }
    }
  }

  handleButton(state, radio);

  // ---------------------------------------------------------
  // Bluetooth command handling (kept as a manual override/backup)
  // ---------------------------------------------------------
  if (Serial2.available()) {
    char command = Serial2.read();
    if (command == '\n' || command == '\r' || command == ' ') return;

    if (command == 'A' || command == 'a') {
      state.selectedVehicle = 'A'; state.buttonStep = 1;
      Serial.println(F("-> MODE: AMBULANCE"));
      requestScreenRedraw(state);
    } else if (command == 'P' || command == 'p') {
      state.selectedVehicle = 'P'; state.buttonStep = 2;
      Serial.println(F("-> MODE: POLICE"));
      requestScreenRedraw(state);
    } else if (command == 'I' || command == 'i') {
      state.selectedVehicle = 'I'; state.buttonStep = 0;
      Serial.println(F("-> MODE: FIRE TRUCK"));
      requestScreenRedraw(state);
    } else if (command == 'M' || command == 'm') {
      state.broadcastEnabled = true;
      Serial.println(F("[TRIGGER] Broadcast armed."));
    } else if (command == 'S' || command == 's') {
      state.emergencyActive = true;
      state.buttonStep = 3;
      Serial.println(F("[ALARM] Emergency active!"));
    } else if (command == 'N' || command == 'n') {
      state.emergencyActive = false;
      state.broadcastEnabled = false;
      state.buttonStep = 0;
      sirenStop();
      requestScreenRedraw(state);

      RadioPacket cancelPacket = {0.0, 0.0, 'X'};
      radioSendPacket(radio, cancelPacket);
      Serial.println(F("[RESET] Back to idle mode. Cancel signal sent to intersection."));
    } else if (command == 'R' || command == 'r') {
      // Return to the main menu: secure the intersection first, then reset.
      RadioPacket cancelPacket = {0.0, 0.0, 'X'};
      radioSendPacket(radio, cancelPacket);
      Serial.println(F("[NAV] Returning to main menu..."));
      runModeMenu(state, Serial2, Serial3);
      return;
    }
  }

  // ---------------------------------------------------------
  // State machine + OLED rendering
  // ---------------------------------------------------------
  if (!state.emergencyActive) {
    sirenStop();

    if (state.selectedVehicle != state.previousSelectedVehicle || !state.screenDrawn) {
      display.firstPage();
      do {
        drawIdleScreen(state.selectedVehicle);
      } while (display.nextPage());

      state.previousSelectedVehicle = state.selectedVehicle;
      state.screenDrawn = true;
    }
  } else {
    unsigned long now = millis();
    if (now - state.lastAnimMs >= 250) {
      state.lastAnimMs = now;
      state.animFrame = !state.animFrame;

      display.firstPage();
      do {
        drawEmergencyScreen(state.selectedVehicle, state.animFrame);
      } while (display.nextPage());
    }

    sirenUpdate(state.selectedVehicle, siren, now);

    // ---------------------------------------------------------
    // Radio broadcast (every 500 ms while armed)
    // ---------------------------------------------------------
    if (state.broadcastEnabled && (now - state.lastRadioSendMs >= 500)) {
      state.lastRadioSendMs = now;

      if (state.gpsEnabled) {
        packet.latitude  = gps.location.lat();
        packet.longitude = gps.location.lng();
      } else {
        packet.latitude  = MANUAL_MODE_LATITUDE;
        packet.longitude = MANUAL_MODE_LONGITUDE;
      }
      packet.status = state.selectedVehicle;

      // Fire-and-forget: no ack is requested from the receivers.
      Serial.println(F("[NRF24] Packet sent (no ack requested)."));
      radioSendPacket(radio, packet);
    }
  }
}
