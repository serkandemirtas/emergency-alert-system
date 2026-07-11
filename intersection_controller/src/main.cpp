// Intersection controller.
//
// Runs a normal two-way traffic light cycle with cross-fade
// transitions, and switches to a fixed priority pattern (K1 green /
// K2 red) plus opens the barrier whenever an emergency vehicle
// broadcast is received over NRF24L01. Also tracks whether the
// emergency lane is physically occupied and reports status on an LCD.

#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#include "config.h"
#include "radio_packet.h"
#include "radio_comm.h"
#include "traffic_light.h"
#include "barrier_control.h"
#include "lane_sensor.h"
#include "lcd_display.h"

RF24 radio(CE_PIN, CSN_PIN);
RadioPacket incomingPacket;

Servo barrier;
BarrierState barrierState;

LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long lastLcdUpdateMs = 0;

TrafficLightState trafficLight;

bool laneOccupied = false;
bool previousLaneOccupied = false;
unsigned long lastLaneMeasureMs = 0;

struct EmergencyState {
  bool active = false;
  char vehicleType = ' ';
  bool wasActive = false;
  unsigned long lastPacketMs = 0;
};
EmergencyState emergency;

void resetToNormalMode(unsigned long now) {
  emergency.active = false;
  emergency.vehicleType = ' ';
  resetCycleToState0(trafficLight, now);
  Serial.println(F("[INFO] Returned to normal mode."));
}

void setup() {
  Serial.begin(9600);

  pinMode(K1_RED, OUTPUT); pinMode(K1_YELLOW, OUTPUT); pinMode(K1_GREEN, OUTPUT);
  pinMode(K2_RED, OUTPUT); pinMode(K2_YELLOW, OUTPUT); pinMode(K2_GREEN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);

  barrier.attach(SERVO_PIN);
  barrier.write(SERVO_CLOSED);

  lcd.init(); lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("System starting ");
  delay(1500);

  radioInit(radio);

  applyState(trafficLight.currentState);
  trafficLight.stateStartMs = millis();
}

void loop() {
  unsigned long now = millis();

  if (radioReceivePacket(radio, incomingPacket)) {
    if (incomingPacket.status == 'X') {
      if (emergency.active) {
        resetToNormalMode(now);
      }
    } else if (incomingPacket.status == 'I' || incomingPacket.status == 'A' || incomingPacket.status == 'P') {
      emergency.active = true;
      emergency.vehicleType = incomingPacket.status;
      emergency.lastPacketMs = now;
    }
  }

  if (emergency.active && (now - emergency.lastPacketMs >= EMERGENCY_TIMEOUT_MS)) {
    resetToNormalMode(now);
  }

  if (now - lastLaneMeasureMs >= MEASURE_INTERVAL_MS) {
    lastLaneMeasureMs = now;
    int distanceCm = measureLaneDistanceCm();
    laneOccupied = (distanceCm < LANE_THRESHOLD_CM);
    if (laneOccupied != previousLaneOccupied) {
      previousLaneOccupied = laneOccupied;
    }
  }

  barrierState.targetAngle = emergency.active ? SERVO_OPEN : SERVO_CLOSED;
  barrierUpdate(barrier, barrierState, now);

  if (emergency.active) {
    if (!emergency.wasActive) {
      applyEmergencyLights();
    }
  } else {
    updateNormalCycle(trafficLight, now);
  }
  emergency.wasActive = emergency.active;

  if (now - lastLcdUpdateMs >= LCD_UPDATE_INTERVAL_MS) {
    lastLcdUpdateMs = now;
    updateLcd(lcd, emergency.active, emergency.vehicleType, laneOccupied);
  }
}
