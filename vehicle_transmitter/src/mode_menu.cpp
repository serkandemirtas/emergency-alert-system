#include "mode_menu.h"
#include "display.h"
#include "siren.h"
#include "gps_handler.h"

void runModeMenu(VehicleState &state, Stream &bluetooth, Stream &gpsSerial) {
  sirenStop();
  state.emergencyActive = false;
  state.broadcastEnabled = false;
  state.screenDrawn = false;
  state.previousSelectedVehicle = 'X';
  state.buttonStep = 0;

  Serial.println(F("\n========================================"));
  Serial.println(F("MAIN MENU TRIGGERED. SELECT MODE:"));
  Serial.println(F("1 -> Real GPS mode"));
  Serial.println(F("2 -> Manual Bluetooth mode"));
  Serial.println(F("========================================"));

  display.firstPage();
  do {
    display.setFont(u8g2_font_9x15B_tr);
    display.drawStr(12, 20, "SELECT MODE");
    display.setFont(u8g2_font_5x7_tf);
    display.drawStr(10, 42, "[1] -> Real GPS mode");
    display.drawStr(10, 54, "[2] -> Manual BT mode");
  } while (display.nextPage());

  // Drain the Bluetooth buffer so stale characters can't pick a mode for us.
  while (bluetooth.available() > 0) { bluetooth.read(); }

  while (true) {
    if (bluetooth.available()) {
      char choice = bluetooth.read();
      if (choice == '1') {
        state.gpsEnabled = true;
        Serial.println(F("[SELECT] GPS mode active."));
        break;
      } else if (choice == '2') {
        state.gpsEnabled = false;
        Serial.println(F("[SELECT] Manual Bluetooth mode active."));
        break;
      }
    }
  }

  if (state.gpsEnabled) {
    Serial.println(F("[GPS] Waiting for satellite fix..."));
    display.firstPage();
    do {
      display.setFont(u8g2_font_5x7_tf);
      display.drawStr(15, 35, "Waiting for GPS...");
    } while (display.nextPage());

    unsigned long searchTimer = millis();
    while (!gps.location.isValid()) {
      gpsPoll(gpsSerial);

      // Allow bailing back to the menu with 'R' while waiting for a fix.
      if (bluetooth.available()) {
        char escape = bluetooth.read();
        if (escape == 'R' || escape == 'r') {
          runModeMenu(state, bluetooth, gpsSerial);
          return;
        }
      }

      if (millis() - searchTimer >= 2000) {
        searchTimer = millis();
        Serial.println(F("[GPS] Searching for signal..."));
      }
    }
    Serial.println(F("[OK] GPS fix acquired!"));
  }
}
