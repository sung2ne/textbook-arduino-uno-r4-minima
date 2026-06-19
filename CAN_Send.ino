#include <Arduino_CAN.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  // D4(TX), D5(RX) 핀 사용, 500kbps
  if (!CAN.begin(500E3)) {
    Serial.println("CAN 초기화 실패!");
    while (1);
  }
  Serial.println("CAN 초기화 완료");
}

void loop() {
  // 표준 프레임: ID=0x100, 데이터 4바이트
  CanMsg msg(CanStandardId(0x100), 4, (uint8_t[]){0x01, 0x02, 0x03, 0x04});
  if (CAN.write(msg) > 0) {
    Serial.println("CAN 메시지 전송 성공");
  } else {
    Serial.println("전송 실패 (트랜시버 미연결 시 정상)");
  }
  delay(1000);
}
