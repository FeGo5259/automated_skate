#include "pot.h"
#include "config.h"

uint8_t pot_read_throttle() {
  int raw = analogRead(POT_PIN); // 0..1023 en Nano 33 IoT
  raw = constrain(raw, 0, 1023);
  return (uint8_t)map(raw, 0, 1023, 0, 255);
}
