#include <math.h>

const int btnPin = 2;    // 파형 선택 버튼
const int potPin = A1;   // 주파수 조절 가변저항 (A0는 DAC 전용)
int waveMode = 0;        // 0=사인, 1=삼각, 2=톱니
bool lastBtn = HIGH;

void setup() {
  analogWriteResolution(12);
  pinMode(btnPin, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  bool btn = digitalRead(btnPin);
  if (btn == LOW && lastBtn == HIGH) {
    waveMode = (waveMode + 1) % 3;
    const char* names[] = {"사인파", "삼각파", "톱니파"};
    Serial.print("파형: "); Serial.println(names[waveMode]);
    delay(50);
  }
  lastBtn = btn;

  int potVal = analogRead(potPin);
  int stepDelay = map(potVal, 0, 1023, 200, 3000);  // µs per step

  for (int i = 0; i < 64; i++) {
    float t = (float)i / 64.0f;
    int val = 0;
    if (waveMode == 0) {
      val = (int)((sinf(t * 2.0f * PI) + 1.0f) * 2047.5f);
    } else if (waveMode == 1) {
      val = (t < 0.5f) ? (int)(t * 2.0f * 4095) : (int)((1.0f - t) * 2.0f * 4095);
    } else {
      val = (int)(t * 4095);
    }
    analogWrite(A0, val);
    delayMicroseconds(stepDelay);
  }
}
