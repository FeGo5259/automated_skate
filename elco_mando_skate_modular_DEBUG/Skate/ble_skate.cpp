#include "ble_skate.h"
#include "config.h"

static BLEDevice peripheral;
static BLECharacteristic throttleChar;
static BLECharacteristic speedChar;

static unsigned long lastScanRestartMs = 0;

static void restartScanIfNeeded() {
  // Asegura que si no estamos conectados, el escaneo sigue vivo.
  unsigned long now = millis();
  if (now - lastScanRestartMs >= 1500) {
    lastScanRestartMs = now;
    BLE.scanForName(TARGET_NAME);
#if DEBUG_BLE
    Serial.println(F("[BLE] scanForName(TARGET_NAME)"));
#endif
  }
}

bool ble_skate_init() {
  if (!BLE.begin()) return false;
  BLE.scanForName(TARGET_NAME);
#if DEBUG_BLE
  Serial.print(F("[BLE] Central init. Scanning for: "));
  Serial.println(TARGET_NAME);
#endif
  return true;
}

void ble_skate_poll() {
  BLE.poll();
}

bool ble_skate_is_connected() {
  return (peripheral && peripheral.connected());
}

bool ble_skate_update_connection() {
  if (ble_skate_is_connected()) return true;

  restartScanIfNeeded();

  BLEDevice found = BLE.available();
  if (!found) return false;
  if (found.localName() != TARGET_NAME) return false;

  BLE.stopScan();

#if DEBUG_BLE
  Serial.print(F("[BLE] Found peripheral name="));
  Serial.print(found.localName());
  Serial.print(F(" addr="));
  Serial.println(found.address());
  Serial.println(F("[BLE] Connecting..."));
#endif

  if (!found.connect()) {
#if DEBUG_BLE
    Serial.println(F("[BLE] connect() FAILED"));
#endif
    BLE.scanForName(TARGET_NAME);
    return false;
  }
  if (!found.discoverAttributes()) {
#if DEBUG_BLE
    Serial.println(F("[BLE] discoverAttributes() FAILED"));
#endif
    found.disconnect();
    BLE.scanForName(TARGET_NAME);
    return false;
  }

  throttleChar = found.characteristic(BLE_THROTTLE_UUID);
  if (!throttleChar || !throttleChar.canSubscribe() || !throttleChar.subscribe()) {
#if DEBUG_BLE
    Serial.println(F("[BLE] throttle subscribe FAILED"));
#endif
    found.disconnect();
    BLE.scanForName(TARGET_NAME);
    return false;
  }

  speedChar = found.characteristic(BLE_SPEED_UUID);
  if (!speedChar || !speedChar.canWrite()) {
#if DEBUG_BLE
    Serial.println(F("[BLE] speedChar write NOT allowed / not found"));
#endif
    found.disconnect();
    BLE.scanForName(TARGET_NAME);
    return false;
  }

  peripheral = found;

#if DEBUG_BLE
  Serial.println(F("[BLE] CONNECTED + subscribed(throttle) + ready(write speed)"));
#endif
  return true;
}

bool ble_skate_get_throttle_if_updated(uint8_t &outThrottle) {
  if (!ble_skate_is_connected()) return false;
  if (!throttleChar.valueUpdated()) return false;

  uint8_t t = 0;
  throttleChar.readValue(t);
  outThrottle = t;

#if DEBUG_BLE
  Serial.print(F("[BLE RX throttle] ms="));
  Serial.print(millis());
  Serial.print(F(" t="));
  Serial.println((int)t);
#endif

  return true;
}

bool ble_skate_write_speed10(uint16_t speed10) {
  if (!ble_skate_is_connected()) return false;

  uint8_t b0 = (uint8_t)(speed10 & 0xFF);
  uint8_t b1 = (uint8_t)(speed10 >> 8);
  uint8_t buf[2] = { b0, b1 };

  bool ok = speedChar.writeValue(buf, 2);

#if DEBUG_BLE
  Serial.print(F("[BLE TX speed] ms="));
  Serial.print(millis());
  Serial.print(F(" speed10="));
  Serial.print(speed10);
  Serial.print(F(" bytes="));
  Serial.print(b0, HEX);
  Serial.print(F(" "));
  Serial.print(b1, HEX);
  Serial.print(F(" ok="));
  Serial.println(ok ? F("1") : F("0"));
#endif

  return ok;
}
