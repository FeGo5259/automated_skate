#pragma once
#include <Arduino.h>

// ===== BLE =====
static const char* const TARGET_NAME = "MANDO_SKATE";
static const char* const BLE_SERVICE_UUID  = "19B10000-E8F2-537E-4F6C-D104768A1214";
static const char* const BLE_THROTTLE_UUID = "19B10001-E8F2-537E-4F6C-D104768A1214";
static const char* const BLE_SPEED_UUID    = "19B10002-E8F2-537E-4F6C-D104768A1214";

// ===== ESC (salidas servo) =====
static const int ESC1_PIN = 9;   // D9
static const int ESC2_PIN = 10;  // D10

static const int ESC_MIN_US = 1000; // stop/min típico ESC RC
static const int ESC_MAX_US = 2000; // max

// ===== Rampa software =====
static const unsigned long RAMP_PERIOD_MS = 20;
static const uint8_t UP_STEP   = 2;
static const uint8_t DOWN_STEP = 8;
static const uint8_t DEADZONE  = 3;

// ===== IMU (velocidad estimada) =====
static constexpr float G_MS2 = 9.80665f;
static constexpr int FORWARD_AXIS = 0;     // 0=X, 1=Y, 2=Z
static constexpr float LP_ALPHA = 0.98f;   // filtro lento (quitar componente lenta)
static constexpr float A_SMALL_MS2 = 0.15f;

static const unsigned long SPEED_SEND_PERIOD_MS = 100;

// ===== Debug =====
#define DEBUG_BLE 1
#define DEBUG_BLE_RATE_MS 200
