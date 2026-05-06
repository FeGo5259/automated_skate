#pragma once
#include <Arduino.h>
#include <ArduinoBLE.h>

// Inicializa BLE (service + throttle notify + speed write)
bool ble_mando_init();

// Llamar en loop() para procesar BLE
void ble_mando_poll();

// Publica el throttle (notify)
void ble_mando_set_throttle(uint8_t t);

// Si el skate ha escrito velocidad, devuelve true y rellena speed10 (km/h*10)
bool ble_mando_read_speed10_if_written(uint16_t &speed10);
