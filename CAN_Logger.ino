#include <Arduino_CAN.h>

const int sensorPin = A1;

void printCanMsg(const CanMsg& msg) {
  Serial.print("[CAN] ID=0x");
  Serial.print(msg.id, HEX);
  Serial.print(" Data:");
  for (int i = 0; i < msg.data_length; i++) {
    Serial.print(" 0x");
    if (msg.data[i] < 0x10) Serial.print("0");
    Serial.print(msg.data[i], HEX);
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  analogReadResolution(10);

  bool canOk = CAN.begin(500E3);
  Serial.println(canOk ? "CAN 초기화 완료" : "CAN 초기화 실패 (시뮬레이션 모드)");
}

void loop() {
  int raw = analogRead(sensorPin);
  uint8_t hi = (raw >> 8) & 0xFF;
  uint8_t lo = raw & 0xFF;

  uint8_t data[4] = {0xA1, hi, lo, 0x00};
  CanMsg msg(CanStandardId(0x200), 4, data);

  printCanMsg(msg);
  CAN.write(msg);
  delay(500);
}
