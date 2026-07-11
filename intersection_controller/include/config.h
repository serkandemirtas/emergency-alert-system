#pragma once

// --- NRF24L01 radio pins ---
#define CE_PIN  49
#define CSN_PIN 53

// Radio address shared with the vehicle transmitter.
static const byte RADIO_ADDRESS[6] = "00001";

// --- Traffic light LEDs (two approaches, K1 and K2) ---
const int K1_RED = 2, K1_YELLOW = 3, K1_GREEN = 9;
const int K2_RED = 4, K2_YELLOW = 6, K2_GREEN = 10;

// --- Barrier servo ---
const int SERVO_PIN    = 11;
const int SERVO_CLOSED = 90;
const int SERVO_OPEN   = 0;

// --- HC-SR04 lane-occupancy sensor ---
const int TRIG_PIN       = 7;
const int ECHO_PIN       = 8;
const int LANE_THRESHOLD_CM = 20;
const unsigned long MEASURE_INTERVAL_MS = 200;

// --- LCD ---
const unsigned long LCD_UPDATE_INTERVAL_MS = 300;

// --- Emergency handling ---
const unsigned long EMERGENCY_TIMEOUT_MS = 3000;

// --- Normal traffic light state machine timings ---
const unsigned long GREEN_DURATION_MS      = 5000;
const unsigned long YELLOW_DURATION_MS     = 2000;
const unsigned long TRANSITION_DURATION_MS = 1000;
