#pragma once

// --- Motor driver pins (L298N-style) ---
#define ENA 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define ENB 6

// --- HC-SR04 ultrasonic sensor ---
#define TRIG 3
#define ECHO 4

const int SAFE_DISTANCE_CM = 30;
const int TURN_DURATION_MS = 350;
const int MOTOR_SPEED      = 100;
