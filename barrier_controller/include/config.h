#pragma once

// --- NRF24L01 radio pins ---
#define CE_PIN  49
#define CSN_PIN 53

// Radio address shared with the vehicle transmitter.
static const byte RADIO_ADDRESS[6] = "00001";

// --- Barrier servo ---
const int SERVO_PIN    = 11;
const int SERVO_CLOSED = 90;
const int SERVO_OPEN   = 0;

// --- Countdown displays (TM1637) ---
#define K1_TM_CLK 12
#define K1_TM_DIO 13
#define K2_TM_CLK 14
#define K2_TM_DIO 15

const int COUNTDOWN_START_SECONDS = 15;

// --- Emergency handling ---
const unsigned long EMERGENCY_TIMEOUT_MS = 3000;
