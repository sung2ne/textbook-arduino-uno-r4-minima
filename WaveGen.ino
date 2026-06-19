#include <math.h>

void setup() {
  analogWriteResolution(12);
}

void sinWave() {
  for (int i = 0; i < 64; i++) {
    float t = (float)i / 64.0f;
    int val = (int)((sinf(t * 2.0f * PI) + 1.0f) * 2047.5f);
    analogWrite(A0, val);
    delayMicroseconds(500);
  }
}

void triangleWave() {
  for (int i = 0; i < 64; i++) {
    float t = (float)i / 64.0f;
    int val = (t < 0.5f) ? (int)(t * 2.0f * 4095) : (int)((1.0f - t) * 2.0f * 4095);
    analogWrite(A0, val);
    delayMicroseconds(500);
  }
}

void sawtoothWave() {
  for (int i = 0; i < 64; i++) {
    int val = (int)((float)i / 64.0f * 4095);
    analogWrite(A0, val);
    delayMicroseconds(500);
  }
}

void loop() {
  sinWave();
}
