#pragma once

#include <TinyGPS++.h>

extern TinyGPSPlus gps;

// Feeds any bytes waiting on the GPS serial port into the parser.
// Call every loop iteration while GPS mode is active.
void gpsPoll(Stream &gpsSerial);
