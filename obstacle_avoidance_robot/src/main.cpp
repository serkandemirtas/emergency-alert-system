// Autonomous obstacle-avoidance rover.
//
// Drives forward until the front ultrasonic sensor detects an
// obstacle within SAFE_DISTANCE_CM, then checks right and left in
// turn to find a clear path. If every direction is blocked, it
// backs up and performs a U-turn.

#include <Arduino.h>
#include "config.h"
#include "ultrasonic_sensor.h"
#include "motor_control.h"

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);

  stopMotors();
  Serial.println(F("System ready."));
  delay(2000);
}

void loop() {
  int frontDistance = measureDistanceCm();
  Serial.print(F("Front: ")); Serial.println(frontDistance);

  if (frontDistance == 0) {
    bool gotReading = false;
    for (int i = 0; i < 3; i++) {
      delay(50);
      int retryDistance = measureDistanceCm();
      if (retryDistance > 0) {
        frontDistance = retryDistance;
        gotReading = true;
        break;
      }
    }
    if (!gotReading) {
      Serial.println(F("Sensor read failed, continuing forward."));
      moveForward();
      return;
    }
  }

  if (frontDistance >= SAFE_DISTANCE_CM) {
    moveForward();
    return;
  }

  // Obstacle ahead.
  stopMotors();
  delay(200);

  // 1. Check right.
  Serial.println(F("Obstacle! Checking right..."));
  turnRight();
  delay(TURN_DURATION_MS);
  stopMotors();
  delay(200);

  int rightDistance = measureDistanceCm();
  Serial.print(F("Right: ")); Serial.println(rightDistance);

  if (rightDistance > 0 && rightDistance >= SAFE_DISTANCE_CM) {
    Serial.println(F("Right is clear."));
    moveForward();
    return;
  }

  // 2. Check left.
  Serial.println(F("Right blocked! Checking left..."));
  turnLeft();
  delay(TURN_DURATION_MS * 2);
  stopMotors();
  delay(200);

  int leftDistance = measureDistanceCm();
  Serial.print(F("Left: ")); Serial.println(leftDistance);

  if (leftDistance > 0 && leftDistance >= SAFE_DISTANCE_CM) {
    Serial.println(F("Left is clear."));
    moveForward();
    return;
  }

  // 3. Everything blocked: back up and U-turn.
  Serial.println(F("Everything blocked! Reversing + U-turn."));
  turnRight();
  delay(TURN_DURATION_MS);
  stopMotors();
  delay(200);

  moveBackward();
  delay(700);
  stopMotors();
  delay(200);

  turnRight();
  delay(TURN_DURATION_MS * 2);
  stopMotors();
  delay(200);
}
