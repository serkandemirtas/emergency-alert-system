#pragma once

#include <LiquidCrystal_I2C.h>

// Renders the current status (emergency vehicle type / lane occupancy,
// or normal-mode status) onto the 16x2 LCD.
void updateLcd(LiquidCrystal_I2C &lcd, bool emergencyActive, char vehicleType, bool laneOccupied);
