#include "config.h"
#include "ble_skate.h"
#include "esc_servo.h"
#include "imu_speed.h"

static unsigned long lastSpeedSendMs = 0;
static unsigned long lastPrintMs = 0;

static unsigned long throttleRxCount = 0;
static unsigned long speedTxCount = 0;
static unsigned long statsMs = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}

  if (!ble_skate_init()) {
    Serial.println("Fallo BLE.begin()");
    while (1) {}
  }

  esc_init();

  if (!imu_speed_init()) {
    Serial.println("Fallo IMU.begin()");
    while (1) {}
  }

  Serial.println("SKATE listo: recibe throttle (notify), genera servo (D9/D10), estima velocidad y la envía al mando.");
  lastSpeedSendMs = millis();
  lastPrintMs = millis();
  statsMs = millis();
}

void loop() {
  ble_skate_poll();

  // 1) Conexión BLE
  bool connected = ble_skate_update_connection();
  if (!connected) {
    esc_set_target(0);
  }

  // 2) Throttle
  uint8_t t;
  if (ble_skate_get_throttle_if_updated(t)) {
    throttleRxCount++;
    esc_set_target(t);
    Serial.print("[THROTTLE RX] ms=");
    Serial.print(millis());
    Serial.print(" t=");
    Serial.println((int)t);
  }

  // 3) Rampa + servos
  esc_update();

  // 4) IMU -> velocidad
  imu_speed_update();

  // 5) Enviar velocidad al mando
  unsigned long now = millis();
  if (connected && (now - lastSpeedSendMs >= SPEED_SEND_PERIOD_MS)) {
    lastSpeedSendMs = now;

    float v_kmh = imu_speed_get_kmh();
    if (v_kmh < 0) v_kmh = -v_kmh;

    // Clampeo para evitar overflow uint16 si la integral deriva
    float v10f = v_kmh * 10.0f;
    if (v10f < 0) v10f = 0;
    if (v10f > 65535.0f) v10f = 65535.0f;

    uint16_t speed10 = (uint16_t)(v10f);
    bool ok = ble_skate_write_speed10(speed10);
    (void)ok;
    speedTxCount++;

    // Imprime el MISMO valor que se envía (speed10) para comparar 1:1 con el mando
    Serial.print("[SPEED TX] ms=");
    Serial.print(now);
    Serial.print(" speed10=");
    Serial.print(speed10);
    Serial.print(" -> ");
    Serial.print(speed10 / 10.0f, 1);
    Serial.println(" km/h");
  }

  // Estadísticas cada 2s
  if (now - statsMs >= 2000) {
    statsMs = now;
    Serial.print("[STATS] throttleRxCount=");
    Serial.print(throttleRxCount);
    Serial.print(" speedTxCount=");
    Serial.println(speedTxCount);
    throttleRxCount = 0;
    speedTxCount = 0;
  }

  // Debug adicional (applied + v)
  if (now - lastPrintMs > 500) {
    lastPrintMs = now;
    Serial.print("[DBG] Applied=");
    Serial.print((int)esc_get_applied());
    Serial.print(" v_est=");
    Serial.print(imu_speed_get_kmh(), 2);
    Serial.println(" km/h");
  }
}
