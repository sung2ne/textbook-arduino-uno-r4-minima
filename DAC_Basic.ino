void setup() {
  analogWriteResolution(12);  // 12비트 DAC 활성화 (0~4095)
  Serial.begin(9600);
}

void loop() {
  for (int v = 0; v <= 4095; v += 64) {
    analogWrite(A0, v);
    float voltage = v * (5.0f / 4095.0f);
    Serial.print("DAC 값: "); Serial.print(v);
    Serial.print("  출력 전압: "); Serial.print(voltage, 3); Serial.println(" V");
    delay(50);
  }
}
