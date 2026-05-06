#pragma once
#include <Arduino.h>
#include <ArduinoBLE.h>

// Inicializa BLE (central) y empieza escaneo
bool ble_skate_init();

// Llamar en loop() (procesar BLE)
void ble_skate_poll();

// Gestiona conexión (escaneo->connect->discover->subscribe->prepare speedChar)
// Devuelve true si está conectado
bool ble_skate_update_connection();

// Si llegó un throttle nuevo, lo pone en out y devuelve true
bool ble_skate_get_throttle_if_updated(uint8_t &outThrottle);

// Escribe speed10 (km/h*10) en el mando. Devuelve true si lo pudo escribir.
bool ble_skate_write_speed10(uint16_t speed10);

// Devuelve true si conectado
bool ble_skate_is_connected();
