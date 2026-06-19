#include <math.h>
// 연결: A0 → 100Ω → 소형 스피커 → GND

void setup() {
  analogWriteResolution(12);
}

void loop() {
  // 440Hz 사인파 (A4음)
  for (int i = 0; i < 64; i++) {
    float t = (float)i / 64.0f;
    int val = (int)((sinf(t * 2.0f * PI) + 1.0f) * 2047.5f);
    analogWrite(A0, val);
    delayMicroseconds(22);  // 64스텝 × 22µs ≈ 1.4ms → 약 714Hz 근사
  }
}
