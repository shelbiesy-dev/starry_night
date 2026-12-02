#include <Arduino.h>

const int LED_PIN = 13;
const int PRESS_PIN = 1;   // 센서 AO

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(PRESS_PIN);   // 이 모듈은 누르면 작아짐
  int press = 4095 - raw;            // 뒤집기: 누를수록 커지게
  digitalWrite(LED_PIN, press > 1000 ? HIGH : LOW);
  Serial.println(press);
  delay(100);
}
