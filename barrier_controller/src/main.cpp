// Barrier controller.
//
// Opens a servo barrier and runs a 15-second countdown on two TM1637
// displays whenever an emergency vehicle broadcast is received over
// NRF24L01. Closes again on an explicit cancel packet or if no packet
// arrives within EMERGENCY_TIMEOUT_MS (radio link lost).

#include <SPI.h>
#include <RF24.h>
#include <Servo.h>
#include <TM1637Display.h>

#include "config.h"
#include "radio_packet.h"
#include "radio_comm.h"
#include "barrier_control.h"
#include "countdown_display.h"

RF24 radio(CE_PIN, CSN_PIN);
RadioPacket incomingPacket;

Servo barrier;
BarrierState barrierState;

TM1637Display display1(K1_TM_CLK, K1_TM_DIO);
TM1637Display display2(K2_TM_CLK, K2_TM_DIO);
CountdownState countdown;

bool emergencyActive = false;
unsigned long lastPacketMs = 0;

void setup() {
  Serial.begin(9600);

  barrier.attach(SERVO_PIN);
  barrier.write(SERVO_CLOSED);

  display1.setBrightness(5);
  display2.setBrightness(5);
  countdownReset(display1, display2);

  radioInit(radio);

  Serial.println(F("--- BARRIER + COUNTDOWN READY ---"));
}

void loop() {
  unsigned long now = millis();

  if (radioReceivePacket(radio, incomingPacket)) {
    if (incomingPacket.status == 'X') {
      if (emergencyActive) {
        Serial.println(F("[RADIO] Normal mode. Closing barrier."));
        emergencyActive = false;
        countdownReset(display1, display2);
      }
    } else if (incomingPacket.status == 'I' || incomingPacket.status == 'A' || incomingPacket.status == 'P') {
      if (!emergencyActive) {
        Serial.println(F("[RADIO] Emergency detected. Starting countdown!"));
        countdownStart(display1, display2, countdown, now, COUNTDOWN_START_SECONDS);
      }
      emergencyActive = true;
      lastPacketMs = now;
    }
  }

  if (emergencyActive && (now - lastPacketMs >= EMERGENCY_TIMEOUT_MS)) {
    Serial.println(F("[TIMEOUT] Signal lost! Returning to normal mode."));
    emergencyActive = false;
    countdownReset(display1, display2);
  }

  if (emergencyActive) {
    countdownTick(display1, display2, countdown, now);
  }

  barrierState.targetAngle = emergencyActive ? SERVO_OPEN : SERVO_CLOSED;
  barrierUpdate(barrier, barrierState, now);
}
