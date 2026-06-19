#include "RTC.h"

void setup() {
  Serial.begin(9600);
  while (!Serial);
  RTC.begin();

  Serial.println("시각을 입력하세요 (HH:MM:SS 형식):");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 8 && input[2] == ':' && input[5] == ':') {
      int h = input.substring(0, 2).toInt();
      int m = input.substring(3, 5).toInt();
      int s = input.substring(6, 8).toInt();

      RTCTime t(1, Month::JANUARY, 2026, h, m, s, DayOfWeek::THURSDAY, SaveLight::SAVING_TIME_INACTIVE);
      RTC.setTime(t);
      Serial.print("설정 완료: ");
      Serial.print(h); Serial.print(":");
      Serial.print(m); Serial.print(":");
      Serial.println(s);
    } else {
      Serial.println("형식 오류. HH:MM:SS 로 입력하세요.");
    }
  }

  RTCTime now;
  RTC.getTime(now);
  Serial.print(now.getHour()); Serial.print(":");
  Serial.print(now.getMinutes()); Serial.print(":");
  Serial.println(now.getSeconds());
  delay(1000);
}
