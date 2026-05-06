#include "battery_buzzer.h"
#include "config.h"

enum class BeepState : uint8_t { IDLE, ON, OFF };

static BeepState state = BeepState::IDLE;
static int remainingBeeps = 0;
static unsigned long nextChangeMs = 0;

static unsigned long lastButtonPressMs = 0;

static int countLows() {
  int c = 0;
  if (digitalRead(BAT_LED1_PIN) == LOW) c++;
  if (digitalRead(BAT_LED2_PIN) == LOW) c++;
  if (digitalRead(BAT_LED3_PIN) == LOW) c++;
  if (digitalRead(BAT_LED4_PIN) == LOW) c++;
  return c;
}

void battery_buzzer_init() {
  pinMode(BAT_LED1_PIN, INPUT_PULLUP);
  pinMode(BAT_LED2_PIN, INPUT_PULLUP);
  pinMode(BAT_LED3_PIN, INPUT_PULLUP);
  pinMode(BAT_LED4_PIN, INPUT_PULLUP);

  pinMode(BAT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIEZO_PIN, OUTPUT);
  noTone(PIEZO_PIN);

  state = BeepState::IDLE;
  remainingBeeps = 0;
  nextChangeMs = 0;
  lastButtonPressMs = 0;
}

static void startBeepSequence(int n) {
  if (n <= 0) return; // 0% -> no pitidos (si queréis pitido largo, se cambia aquí)
  remainingBeeps = n;
  state = BeepState::ON;
  tone(PIEZO_PIN, BEEP_FREQ_HZ);
  nextChangeMs = millis() + BEEP_ON_MS;
}

void battery_buzzer_update() {
  unsigned long now = millis();

  // 1) Detectar pulsación (debounce)
  bool pressed = (digitalRead(BAT_BUTTON_PIN) == LOW);
  if (pressed && (now - lastButtonPressMs > BUTTON_DEBOUNCE_MS) && state == BeepState::IDLE) {
    lastButtonPressMs = now;
    int n = countLows(); // nº LEDs encendidos = nº LOW
    startBeepSequence(n);
  }

  // 2) Máquina de estados de pitidos (no bloquea)
  if (state == BeepState::IDLE) return;
  if (now < nextChangeMs) return;

  if (state == BeepState::ON) {
    // Apagar
    noTone(PIEZO_PIN);
    state = BeepState::OFF;
    nextChangeMs = now + BEEP_OFF_MS;
  } else if (state == BeepState::OFF) {
    remainingBeeps--;
    if (remainingBeeps <= 0) {
      state = BeepState::IDLE;
      noTone(PIEZO_PIN);
    } else {
      // Siguiente pitido
      tone(PIEZO_PIN, BEEP_FREQ_HZ);
      state = BeepState::ON;
      nextChangeMs = now + BEEP_ON_MS;
    }
  }
}
