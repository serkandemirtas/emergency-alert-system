#include "gps_handler.h"

TinyGPSPlus gps;

void gpsPoll(Stream &gpsSerial) {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }
}
