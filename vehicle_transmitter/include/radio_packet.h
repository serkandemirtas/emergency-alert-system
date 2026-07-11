#pragma once

// Packet broadcast over NRF24L01 to the intersection and barrier
// controllers. Packed to a fixed 9-byte layout so it matches the
// receivers exactly regardless of compiler padding.
struct __attribute__((packed)) RadioPacket {
  float latitude;
  float longitude;
  char  status; // 'A' ambulance, 'P' police, 'I' fire truck, 'X' cancel/idle
};
