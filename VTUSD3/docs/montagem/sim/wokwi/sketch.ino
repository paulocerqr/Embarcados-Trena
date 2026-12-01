#include <Wire.h>

constexpr uint8_t PIN_TRIG = 25;
constexpr uint8_t PIN_ECHO = 34;
constexpr uint8_t PIN_BUTTON = 27;
constexpr uint8_t PIN_BUZZER = 26;

void scanI2C() {
  Serial.println("Scanner I2C (SDA=21, SCL=22):");
  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  encontrado 0x%02X\n", addr);
      found++;
    }
  }
  if (found == 0) {
    Serial.println("  nenhum dispositivo");
  }
}

float measureCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (duration == 0) {
    return -1.0f;
  }
  return duration / 58.0f;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  Wire.begin(21, 22);
  delay(500);
  scanI2C();
  Serial.println("Pronto. Pressione o botao (Q) para medir.");
}

void loop() {
  static bool lastPressed = false;
  bool pressed = (digitalRead(PIN_BUTTON) == LOW);

  if (pressed && !lastPressed) {
    float cm = measureCm();
    if (cm < 0) {
      Serial.println("Sem eco");
      tone(PIN_BUZZER, 1000, 100);
      delay(120);
      tone(PIN_BUZZER, 1000, 100);
    } else {
      Serial.printf("Distancia: %.1f cm\n", cm);
      tone(PIN_BUZZER, 2000, 100);
    }
    delay(300);
  }

  lastPressed = pressed;
  delay(20);
}
