#pragma once

// Must stay byte-identical to the transmitter's packet layout.
struct __attribute__((packed)) RadioPacket {
  float latitude;
  float longitude;
  char  status; // 'A' ambulance, 'P' police, 'I' fire truck, 'X' cancel/idle
};
