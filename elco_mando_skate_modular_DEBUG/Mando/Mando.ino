#include "config.h"
#include "ble_mando.h"
#include "pot.h"
#include "battery_buzzer.h"

static unsigned long lastThrottleMs = 0;
static unsigned long lastPotDbgMs = 0;
static unsigned long lastSpeedRxMs = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}

  if (!ble_mando_init()) {
    Serial.println("Fallo BLE.begin()");
    while (1) {}
  }

  battery_buzzer_init();

  Serial.println("MANDO listo: envía throttle (notify) y recibe velocidad (write).");
}

void loop() {
  ble_mando_poll();

  unsigned long now = millis();

  // 1) Enviar throttle cada 20 ms
  if (now - lastThrottleMs >= THROTTLE_PERIOD_MS) {
    lastThrottleMs = now;
    uint8_t t = pot_read_throttle();
    ble_mando_set_throttle(t);
  }

  // Debug extra: imprime pot crudo y throttle mapeado cada 500 ms
  if (now - lastPotDbgMs >= 500) {
    lastPotDbgMs = now;
    int raw = analogRead(POT_PIN);
    uint8_t t = pot_read_throttle();
    Serial.print("[POT] ms=");
    Serial.print(now);
    Serial.print(" raw=");
    Serial.print(raw);
    Serial.print(" t=");
    Serial.println((int)t);
  }

  // 2) Recibir velocidad (km/h * 10) si el skate la ha escrito
  uint16_t speed10 = 0;
  if (ble_mando_read_speed10_if_written(speed10)) {
    lastSpeedRxMs = now;
    Serial.print("[SPEED RX] ms=");
    Serial.print(now);
    Serial.print(" speed10=");
    Serial.print(speed10);
    Serial.print(" -> ");
    Serial.print(speed10 / 10.0f, 1);
    Serial.println(" km/h");
  } else {
    // Cada 1s: si hace mucho que no llega velocidad, avisar
    static unsigned long lastWarnMs = 0;
    if (now - lastWarnMs >= 1000) {
      lastWarnMs = now;
      Serial.print("[SPEED RX] last=");
      Serial.print((now - lastSpeedRxMs));
      Serial.println(" ms ago");
    }
  }

  // 3) Botón batería -> pitidos (no bloqueante)
  battery_buzzer_update();
}
