#include "Keyboard.h"
#include <math.h>

const int modeBtn = 2;
const int macroBtn = 3;
const int waveBtn = 4;
const int safePin = 12;
const int potPin = A1;

bool hidMode = true;
int waveType = 0;
bool lastModeBtn = HIGH;

void setup() {
  analogWriteResolution(12);
  pinMode(modeBtn, INPUT_PULLUP);
  pinMode(macroBtn, INPUT_PULLUP);
  pinMode(waveBtn, INPUT_PULLUP);
  pinMode(safePin, INPUT_PULLUP);
  delay(3000);
  Keyboard.begin();
  Serial.begin(9600);
  Serial.println("매크로+함수발생기 시작 (D2=모드전환)");
}

void sendShortcut(char key) {
  Keyboard.press(KEY_LEFT_CTRL);
  Keyboard.press(key);
  delay(50);
  Keyboard.releaseAll();
}

void outputWave() {
  int potVal = analogRead(potPin);
  int stepDelay = map(potVal, 0, 1023, 200, 3000);
  for (int i = 0; i < 64; i++) {
    float t = (float)i / 64.0f;
    int val = 0;
    if (waveType == 0) val = (int)((sinf(t * 2.0f * PI) + 1.0f) * 2047.5f);
    else if (waveType == 1) val = (t < 0.5f) ? (int)(t * 2.0f * 4095) : (int)((1.0f - t) * 2.0f * 4095);
    else val = (int)(t * 4095);
    analogWrite(A0, val);
    delayMicroseconds(stepDelay);
  }
}

void loop() {
  if (digitalRead(safePin) == LOW) return;

  bool curModeBtn = digitalRead(modeBtn);
  if (curModeBtn == LOW && lastModeBtn == HIGH) {
    hidMode = !hidMode;
    Serial.println(hidMode ? "HID 모드" : "DAC 모드");
    delay(50);
  }
  lastModeBtn = curModeBtn;

  if (hidMode) {
    if (digitalRead(macroBtn) == LOW) {
      sendShortcut('c');
      delay(300);
    }
  } else {
    if (digitalRead(waveBtn) == LOW) {
      waveType = (waveType + 1) % 3;
      delay(200);
    }
    outputWave();
  }
}
