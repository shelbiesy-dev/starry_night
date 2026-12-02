#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

namespace {

constexpr uint8_t PRESS_PIN = 1;
constexpr uint8_t LED_PIN = 13;
constexpr uint8_t BUZZER_PIN = 21;
constexpr uint32_t SAMPLE_INTERVAL_MS = 50;
constexpr uint32_t LED_COMMAND_TIMEOUT_MS = 3000;
constexpr size_t COMMAND_BUFFER_SIZE = 24;

char commandBuffer[COMMAND_BUFFER_SIZE];
size_t commandLength = 0;
uint32_t lastSampleAt = 0;
uint32_t lastLedCommandAt = 0;
uint8_t commandedLedBrightness = 0;
uint8_t appliedLedBrightness = 0;
bool receivedLedCommand = false;
bool dingInProgress = false;
uint8_t dingStep = 0;
uint32_t nextDingAt = 0;

void setLedBrightness(uint8_t brightness) {
  if (brightness == appliedLedBrightness) {
    return;
  }

  analogWrite(LED_PIN, brightness);
  appliedLedBrightness = brightness;
}

void startDing(uint32_t now) {
  if (dingInProgress) {
    return;
  }

  dingInProgress = true;
  dingStep = 1;
  tone(BUZZER_PIN, 1047, 120);
  nextDingAt = now + 145;
}

void updateDing(uint32_t now) {
  if (!dingInProgress || static_cast<int32_t>(now - nextDingAt) < 0) {
    return;
  }

  if (dingStep == 1) {
    dingStep = 2;
    tone(BUZZER_PIN, 784, 220);
    nextDingAt = now + 245;
    return;
  }

  noTone(BUZZER_PIN);
  dingInProgress = false;
  dingStep = 0;
}

void handleCommand(char *command) {
  if (strncmp(command, "LED:", 4) == 0) {
    char *end = nullptr;
    const long requested = strtol(command + 4, &end, 10);
    if (end != command + 4 && *end == '\0') {
      commandedLedBrightness = static_cast<uint8_t>(constrain(requested, 0, 255));
      lastLedCommandAt = millis();
      receivedLedCommand = true;
      setLedBrightness(commandedLedBrightness);
    }
    return;
  }

  if (strcmp(command, "BEEP") == 0) {
    startDing(millis());
  }
}

void updateLed(uint32_t now) {
  if (receivedLedCommand && now - lastLedCommandAt < LED_COMMAND_TIMEOUT_MS) {
    setLedBrightness(commandedLedBrightness);
    return;
  }

  const float phase = static_cast<float>(now % 2000) / 2000.0f;
  const float breathe = 0.5f - 0.5f * cosf(phase * 2.0f * PI);
  setLedBrightness(static_cast<uint8_t>(breathe * 120.0f));
}

void readCommands() {
  while (Serial.available() > 0) {
    const char incoming = static_cast<char>(Serial.read());
    if (incoming == '\r') {
      continue;
    }

    if (incoming == '\n') {
      commandBuffer[commandLength] = '\0';
      handleCommand(commandBuffer);
      commandLength = 0;
    } else if (commandLength < COMMAND_BUFFER_SIZE - 1) {
      commandBuffer[commandLength++] = incoming;
    } else {
      commandLength = 0;
    }
  }
}

}  // namespace

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  analogReadResolution(12);
  setLedBrightness(0);
  noTone(BUZZER_PIN);
  Serial.begin(115200);
}

void loop() {
  const uint32_t now = millis();
  readCommands();
  updateDing(now);
  updateLed(now);

  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;
    const int raw = analogRead(PRESS_PIN);
    const int pressure = 4095 - raw;
    Serial.println(pressure);
  }
}
