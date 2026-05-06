#pragma once
#include <Arduino.h>

// Inicializa pines de batería + botón + piezo
void battery_buzzer_init();

// Llamar en loop(): si se pulsa el botón, pita N veces (N = nº LEDs encendidos)
// Implementación NO bloqueante (mantiene BLE funcionando).
void battery_buzzer_update();
