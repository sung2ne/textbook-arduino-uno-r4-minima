#include "Mouse.h"

const int btnPin = 2;
const int safePin = 12;

void setup() {
  pinMode(btnPin, INPUT_PULLUP);
  pinMode(safePin, INPUT_PULLUP);
  delay(3000);
  Mouse.begin();
}

void loop() {
  if (digitalRead(safePin) == LOW) return;
  if (digitalRead(btnPin) == LOW) {
    Mouse.move(10, 0, 0);  // 오른쪽으로 10픽셀
    delay(200);
  }
}
