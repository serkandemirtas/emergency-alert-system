#include <Arduino.h>
#include "lane_sensor.h"
#include "config.h"

int measureLaneDistanceCm() {
  int total = 0, validReadings = 0;
  for (int i = 0; i < 3; i++) {
    digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    long duration = pulseIn(ECHO_PIN, HIGH, 5000);
    if (duration > 0) { total += (int)(duration * 0.034 / 2); validReadings++; }
    delay(5);
  }
  return (validReadings == 0) ? 999 : total / validReadings;
}
