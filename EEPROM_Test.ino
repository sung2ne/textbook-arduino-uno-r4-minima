#include <EEPROM.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  float saveVal = 3.14f;
  EEPROM.put(0, saveVal);
  Serial.println("저장 완료");

  float readVal = 0;
  EEPROM.get(0, readVal);
  Serial.print("읽은 값: ");
  Serial.println(readVal, 4);
}

void loop() {}
