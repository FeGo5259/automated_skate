#pragma once
#include <Arduino.h>

// Inicializa IMU y calibra bias (2s)
bool imu_speed_init();

// Llamar en loop(): actualiza estimación de velocidad
void imu_speed_update();

// Devuelve velocidad estimada en km/h (>=0 para demo)
float imu_speed_get_kmh();
