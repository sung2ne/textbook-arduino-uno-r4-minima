#include "RTC.h"

const int buzzerPin = 8;
const int btnPin = 2;
volatile bool alarmFired = false;

void alarmCallback() { alarmFired = true; }

void setup() {
  Serial.begin(9600);
  while (!Serial);
  pinMode(buzzerPin, OUTPUT);
  pinMode(btnPin, INPUT_PULLUP);
  RTC.begin();

  RTCTime startTime(19, Month::MAY, 2026, 9, 0, 0, DayOfWeek::TUESDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(startTime);

  RTCTime alarmTime;
  alarmTime.setHour(9); alarmTime.setMinute(0); alarmTime.setSecond(10);
  RTC.setAlarmCallback(alarmCallback, alarmTime, AlarmMatch::MATCH_HHMMSS);

  Serial.println("알람 설정: 09:00:10");
}

void loop() {
  RTCTime now;
  RTC.getTime(now);
  Serial.print(now.getHour()); Serial.print(":");
  Serial.print(now.getMinutes()); Serial.print(":");
  Serial.println(now.getSeconds());

  if (alarmFired) {
    Serial.println("*** 알람! ***");
    for (int i = 0; i < 3; i++) {
      digitalWrite(buzzerPin, HIGH); delay(200);
      digitalWrite(buzzerPin, LOW);  delay(200);
    }
    alarmFired = false;
  }

  if (digitalRead(btnPin) == LOW) {
    Serial.println("알람 해제");
    alarmFired = false;
    delay(300);
  }
  delay(1000);
}
