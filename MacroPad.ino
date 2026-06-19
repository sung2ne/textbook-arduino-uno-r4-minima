#include "Keyboard.h"

const int safePin = 12;   // LOW이면 모든 HID 비활성화
const int btn1 = 2;  // Ctrl+C
const int btn2 = 3;  // Ctrl+V
const int btn3 = 4;  // Ctrl+Z
const int btn4 = 5;  // 사용자 정의 텍스트

void setup() {
  pinMode(safePin, INPUT_PULLUP);
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(btn4, INPUT_PULLUP);
  delay(3000);  // 부팅 직후 자동 입력 방지
  Keyboard.begin();
}

void sendShortcut(char key) {
  Keyboard.press(KEY_LEFT_CTRL);
  Keyboard.press(key);
  delay(50);
  Keyboard.releaseAll();
}

void loop() {
  if (digitalRead(safePin) == LOW) return;

  if (digitalRead(btn1) == LOW) { sendShortcut('c'); delay(300); }
  if (digitalRead(btn2) == LOW) { sendShortcut('v'); delay(300); }
  if (digitalRead(btn3) == LOW) { sendShortcut('z'); delay(300); }
  if (digitalRead(btn4) == LOW) {
    Keyboard.println("Arduino R4 Minima");
    delay(300);
  }
}
