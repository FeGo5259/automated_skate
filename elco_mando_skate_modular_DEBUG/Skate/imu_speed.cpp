#include "imu_speed.h"
#include "config.h"
#include <Arduino_LSM6DS3.h>
#include <math.h>

static float bias_g[3] = {0,0,0};
static float a_lp = 0.0f;
static float v_ms = 0.0f;
static unsigned long last_us = 0;

static void calibrateBias() {
  float sum[3] = {0,0,0};
  int count = 0;
  unsigned long t0 = millis();
  while (millis() - t0 < 2000) {
    float ax, ay, az;
    if (IMU.accelerationAvailable()) {
      IMU.readAcceleration(ax, ay, az);
      sum[0] += ax; sum[1] += ay; sum[2] += az;
      count++;
    }
  }
  if (count == 0) count = 1;
  bias_g[0] = sum[0] / count;
  bias_g[1] = sum[1] / count;
  bias_g[2] = sum[2] / count;
}

bool imu_speed_init() {
  if (!IMU.begin()) return false;
  calibrateBias();
  a_lp = 0.0f;
  v_ms = 0.0f;
  last_us = micros();
  return true;
}

void imu_speed_update() {
  float ax_g, ay_g, az_g;
  if (!IMU.accelerationAvailable()) return;
  IMU.readAcceleration(ax_g, ay_g, az_g);

  ax_g -= bias_g[0];
  ay_g -= bias_g[1];
  az_g -= bias_g[2];

  float a[3] = { ax_g * G_MS2, ay_g * G_MS2, az_g * G_MS2 };
  float a_meas = a[FORWARD_AXIS];

  a_lp = LP_ALPHA * a_lp + (1.0f - LP_ALPHA) * a_meas;
  float a_lin = a_meas - a_lp;

  unsigned long now_us = micros();
  float dt = (now_us - last_us) * 1e-6f;
  last_us = now_us;

  v_ms += a_lin * dt;

  if (fabsf(a_lin) < A_SMALL_MS2) {
    v_ms *= 0.98f; // anti-deriva demo
  }
}

float imu_speed_get_kmh() {
  float v_kmh = v_ms * 3.6f;
  if (v_kmh < 0) v_kmh = -v_kmh; // demo
  return v_kmh;
}
