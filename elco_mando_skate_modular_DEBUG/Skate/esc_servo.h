#pragma once
#include <Arduino.h>

// Inicializa servos y arma ESC (manda stop unos segundos)
void esc_init();

// Fija consigna objetivo (0..255)
void esc_set_target(uint8_t t);

// Llamar en loop(): aplica rampa y actualiza pulsos D9/D10
void esc_update();

// Devuelve el throttle aplicado (0..255) para debug
uint8_t esc_get_applied();
