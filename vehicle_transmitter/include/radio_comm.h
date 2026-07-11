#pragma once

#include <RF24.h>
#include "radio_packet.h"

// Initializes the NRF24L01 in write mode. Halts execution if the
// radio module is not detected, since the whole system depends on it.
void radioInit(RF24 &radio);

// Sends the given packet without waiting for acknowledgement
// (auto-ack is disabled system-wide for lower latency).
void radioSendPacket(RF24 &radio, const RadioPacket &packet);
