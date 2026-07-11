#pragma once

#include <RF24.h>
#include "radio_packet.h"

// Initializes the NRF24L01 in listen mode. Halts execution if the
// radio module is not detected.
void radioInit(RF24 &radio);

// Drains the receive FIFO into `packet`, keeping only the most recent
// entry. Returns true if at least one packet was received.
bool radioReceivePacket(RF24 &radio, RadioPacket &packet);
