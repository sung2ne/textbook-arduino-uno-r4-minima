#include "RTC.h"

volatile bool alarmFired = false;

void alarmCallback() {
  alarmFired = true;
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  RTC.begin();

  RTCTime startTime(19, Month::MAY, 2026, 9, 0, 0, DayOfWeek::TUESDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(startTime);

  RTCTime alarmTime;
  alarmTime.setHour(9); alarmTime.setMinute(0); alarmTime.setSecond(10);
  RTC.setAlarmCallback(alarmCallback, alarmTime, AlarmMatch::MATCH_HHMMSS);
}

void loop() {
  if (alarmFired) {
    Serial.println("알람! 10초가 지났습니다.");
    alarmFired = false;
  }
}
