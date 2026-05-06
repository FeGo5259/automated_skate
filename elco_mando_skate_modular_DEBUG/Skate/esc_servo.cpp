#include "esc_servo.h"
#include "config.h"
#include <Servo.h>

static Servo esc1;
static Servo esc2;

static uint8_t target = 0;
static uint8_t applied = 0;

static unsigned long lastRampMs = 0;

static void writeBothUS(int us) {
  esc1.writeMicroseconds(us);
  esc2.writeMicroseconds(us);
}

static int throttleToPulseUs(uint8_t t) {
  return ESC_MIN_US + (int)t * (ESC_MAX_US - ESC_MIN_US) / 255;
}

void esc_init() {
  esc1.attach(ESC1_PIN);
  esc2.attach(ESC2_PIN);

  // Armado seguro: stop un rato
  writeBothUS(ESC_MIN_US);
  delay(3000);

  target = 0;
  applied = 0;
  lastRampMs = millis();
}

void esc_set_target(uint8_t t) {
  target = t;
}

uint8_t esc_get_applied() {
  return applied;
}

void esc_update() {
  unsigned long now = millis();
  if (now - lastRampMs < RAMP_PERIOD_MS) return;
  lastRampMs = now;

  uint8_t tgt = (target <= DEADZONE) ? 0 : target;

  if (tgt > applied) {
    uint8_t diff = tgt - applied;
    applied += (diff > UP_STEP) ? UP_STEP : diff;
  } else if (tgt < applied) {
    uint8_t diff = applied - tgt;
    applied -= (diff > DOWN_STEP) ? DOWN_STEP : diff;
  }

  int us = throttleToPulseUs(applied);
  writeBothUS(us);
}
