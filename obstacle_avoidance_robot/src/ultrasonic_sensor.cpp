#include <Arduino.h>
#include "ultrasonic_sensor.h"
#include "config.h"

int measureDistanceCm() {
  long total = 0;
  int validReadings = 0;

  for (int i = 0; i < 5; i++) {
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    long duration = pulseIn(ECHO, HIGH, 20000);

    if (duration > 0) {
      int distance = duration * 0.034 / 2;
      if (distance > 0 && distance < 150) {
        total += distance;
        validReadings++;
      }
    }
    delay(10);
  }

  return (validReadings >= 3) ? (total / validReadings) : 0;
}
