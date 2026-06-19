#include "RTC.h"

void setup() {
  Serial.begin(9600);
  while (!Serial);
  RTC.begin();

  RTCTime t(19, Month::MAY, 2026, 9, 0, 0, DayOfWeek::TUESDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(t);
}

void loop() {
  RTCTime now;
  RTC.getTime(now);
  Serial.print(now.getHour()); Serial.print(":");
  Serial.print(now.getMinutes()); Serial.print(":");
  Serial.println(now.getSeconds());
  delay(1000);
}
