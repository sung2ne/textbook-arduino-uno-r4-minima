#include <EEPROM.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  int addr = 0;
  int idx = 0;
  while (addr + sizeof(float) <= EEPROM.length()) {
    float v;
    EEPROM.get(addr, v);
    if (isnan(v) || v < 0.0f || v > 5.5f) break;  // 미기록 영역 감지
    Serial.print(idx++); Serial.print(": ");
    Serial.println(v, 3);
    addr += sizeof(float);
  }
  Serial.println("읽기 완료");
}

void loop() {}
