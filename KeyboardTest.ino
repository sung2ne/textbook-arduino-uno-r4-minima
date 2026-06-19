#include "Keyboard.h"

const int safePin = 12;  // 비상 정지: 이 핀이 LOW이면 HID 작동 안 함

void setup() {
  pinMode(safePin, INPUT_PULLUP);
  delay(3000);  // 부팅 직후 자동 입력 방지
  if (digitalRead(safePin) == LOW) return;
  Keyboard.begin();
  Keyboard.println("Hello from Arduino R4!");
  Keyboard.end();
}

void loop() {}
