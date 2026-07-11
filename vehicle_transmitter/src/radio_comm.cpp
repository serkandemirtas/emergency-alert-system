#include "radio_comm.h"
#include "config.h"

void radioInit(RF24 &radio) {
  if (!radio.begin()) {
    Serial.println(F("FATAL: NRF24L01 not detected!"));
    while (1) {}
  }
  radio.openWritingPipe(RADIO_ADDRESS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.setAutoAck(false);
  radio.setPayloadSize(sizeof(RadioPacket));
  radio.stopListening();
}

void radioSendPacket(RF24 &radio, const RadioPacket &packet) {
  radio.write(&packet, sizeof(packet));
}
