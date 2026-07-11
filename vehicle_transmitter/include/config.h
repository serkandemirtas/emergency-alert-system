#pragma once

// --- NRF24L01 radio pins ---
#define CE_PIN  49
#define CSN_PIN 53

// --- Siren output (piezo/buzzer) ---
#define SIREN_PIN 11

// --- Physical mode select button (active LOW, internal pull-up) ---
#define BUTTON_PIN 5

// Radio address shared with the intersection and barrier controllers.
static const byte RADIO_ADDRESS[6] = "00001";

// Speed threshold (km/h) above which the vehicle is considered to be
// moving and the emergency broadcast is triggered automatically.
static const float AUTO_TRIGGER_SPEED_KMPH = 2.0;

// Fallback coordinates used when GPS is disabled (manual/Bluetooth mode).
static const float MANUAL_MODE_LATITUDE  = 41.0082;
static const float MANUAL_MODE_LONGITUDE = 28.9784;
