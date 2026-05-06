#pragma once

// ===== BLE =====
static const char* const BLE_LOCAL_NAME = "MANDO_SKATE";
static const char* const BLE_SERVICE_UUID  = "19B10000-E8F2-537E-4F6C-D104768A1214";
static const char* const BLE_THROTTLE_UUID = "19B10001-E8F2-537E-4F6C-D104768A1214";
static const char* const BLE_SPEED_UUID    = "19B10002-E8F2-537E-4F6C-D104768A1214";

// ===== Potenciómetro (throttle) =====
static const int POT_PIN = A0;
static const unsigned long THROTTLE_PERIOD_MS = 20; // 50 Hz

// ===== Batería (4 señales de LEDs: LOW = LED encendido) =====
static const int BAT_LED1_PIN = 2;
static const int BAT_LED2_PIN = 3;
static const int BAT_LED3_PIN = 4;
static const int BAT_LED4_PIN = 5;

static const int BAT_BUTTON_PIN = 7; // botón a GND, usando INPUT_PULLUP
static const int PIEZO_PIN      = 6; // piezo a GND

// Parámetros de pitido
static const int BEEP_FREQ_HZ = 2500;
static const unsigned long BEEP_ON_MS  = 120;
static const unsigned long BEEP_OFF_MS = 120;

// Anti-rebote del botón
static const unsigned long BUTTON_DEBOUNCE_MS = 250;

// ===== Debug =====
#define DEBUG_BLE 1
#define DEBUG_BLE_RATE_MS 200
