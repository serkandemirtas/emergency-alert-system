#pragma once

#include <U8g2lib.h>

extern U8G2_SH1106_128X64_NONAME_1_HW_I2C display;

// Idle screen: greeting text plus the currently selected vehicle mode.
void drawIdleScreen(char selectedVehicle);

// Flashing emergency screen for the given vehicle type ('A'/'P'/'I').
// `animFrame` alternates true/false to drive the flashing icons.
void drawEmergencyScreen(char selectedVehicle, bool animFrame);
