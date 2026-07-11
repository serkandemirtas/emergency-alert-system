#include "radio_comm.h"
#include "config.h"

void radioInit(RF24 &radio) {
  if (!radio.begin()) {
    Serial.println(F("ERROR: NRF24L01 not detected!"));
    while (1) {}
  }

  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setAutoAck(false);
  radio.setPayloadSize(sizeof(RadioPacket));
  radio.openReadingPipe(0, RADIO_ADDRESS);
  radio.startListening();
}

bool radioReceivePacket(RF24 &radio, RadioPacket &packet) {
  if (!radio.available()) return false;

  while (radio.available()) {
    radio.read(&packet, sizeof(packet));
  }
  radio.flush_rx();
  return true;
}
