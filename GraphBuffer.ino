const int SAMPLES = 1000;
int adcBuf[SAMPLES];

void setup() {
  Serial.begin(115200);
  while (!Serial);
  analogReadResolution(14);
  Serial.println("1000샘플 수집 시작...");

  unsigned long t = micros();
  for (int i = 0; i < SAMPLES; i++) {
    adcBuf[i] = analogRead(A1);
    delayMicroseconds(1000);
  }
  Serial.print("수집 완료. 소요 시간: ");
  Serial.print(micros() - t);
  Serial.println(" µs");

  for (int i = 0; i < SAMPLES; i++) {
    Serial.println(adcBuf[i]);
  }
}

void loop() {}
