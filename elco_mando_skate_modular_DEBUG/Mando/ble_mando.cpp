#include "ble_mando.h"
#include "config.h"

static BLEService controlService(BLE_SERVICE_UUID);

static BLEByteCharacteristic throttleChar(
  BLE_THROTTLE_UUID,
  BLERead | BLENotify
);

// speed10 = km/h * 10  (uint16_t little-endian)
static BLECharacteristic speedChar(
  BLE_SPEED_UUID,
  BLERead | BLEWrite,
  2
);

static unsigned long lastDbgMs = 0;

bool ble_mando_init() {
  if (!BLE.begin()) {
    return false;
  }

  BLE.setLocalName(BLE_LOCAL_NAME);
  BLE.setAdvertisedService(controlService);

  controlService.addCharacteristic(throttleChar);
  controlService.addCharacteristic(speedChar);
  BLE.addService(controlService);

  throttleChar.writeValue((byte)0);

  uint8_t z[2] = {0, 0};
  speedChar.writeValue(z, 2);

  BLE.advertise();

#if DEBUG_BLE
  Serial.print(F("[BLE] Peripheral init. Advertising as: "));
  Serial.println(BLE_LOCAL_NAME);
#endif

  return true;
}

void ble_mando_poll() {
  BLE.poll();
}

void ble_mando_set_throttle(uint8_t t) {
  throttleChar.writeValue(t);

#if DEBUG_BLE
  unsigned long now = millis();
  if (now - lastDbgMs >= DEBUG_BLE_RATE_MS) {
    lastDbgMs = now;
    Serial.print(F("[BLE TX throttle] ms="));
    Serial.print(now);
    Serial.print(F(" t="));
    Serial.println((int)t);
  }
#endif
}

bool ble_mando_read_speed10_if_written(uint16_t &speed10) {
  if (!speedChar.written()) return false;

  uint8_t buf[2];
  int n = speedChar.readValue(buf, 2);
  if (n != 2) {
#if DEBUG_BLE
    Serial.print(F("[BLE RX speed] readValue bytes="));
    Serial.println(n);
#endif
    return false;
  }

  speed10 = (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);

#if DEBUG_BLE
  Serial.print(F("[BLE RX speed] ms="));
  Serial.print(millis());
  Serial.print(F(" bytes="));
  Serial.print(buf[0], HEX);
  Serial.print(F(" "));
  Serial.print(buf[1], HEX);
  Serial.print(F(" speed10="));
  Serial.println(speed10);
#endif

  return true;
}
