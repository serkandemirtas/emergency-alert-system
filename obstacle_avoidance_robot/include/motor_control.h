#pragma once

// Right motor is wired reversed on this chassis, so IN1/IN2 are
// swapped relative to IN3/IN4 in every function to make both
// wheels agree on "forward".
void moveForward();
void moveBackward();
void turnRight(); // right motor reverse + left motor forward
void turnLeft();  // right motor forward + left motor reverse
void stopMotors();
