#include <Arduino.h>
#include "motor_control.h"
#include "config.h"

void moveForward() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); // right forward (reversed wiring)
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);  // left forward
}

void moveBackward() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  // right backward (reversed wiring)
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); // left backward
}

void turnRight() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  // right backward (reversed wiring)
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);  // left forward
}

void turnLeft() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); // right forward (reversed wiring)
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); // left backward
}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}
