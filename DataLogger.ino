#include "RTC.h"
#include <EEPROM.h>

const int sensorPin = A1;
const int LOG_EVERY_N_SEC = 10;  // 10초마다 기록

volatile bool logFlag = false;
volatile int tickCount = 0;
int eepromAddr = 0;

// Period::ONCE_EVERY_10_SEC는 존재하지 않습니다.
// 1초 콜백에서 카운터로 10초를 셉니다.
void logCallback() {
  tickCount++;
  if (tickCount >= LOG_EVERY_N_SEC) {
    tickCount = 0;
    logFlag = true;
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  analogReadResolution(14);
  RTC.begin();

  RTCTime startTime(19, Month::MAY, 2026, 9, 0, 0, DayOfWeek::TUESDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(startTime);
  RTC.setPeriodicCallback(logCallback, Period::ONCE_EVERY_1_SEC);

  Serial.println("데이터 로거 시작 (10초 주기)");
}

void loop() {
  if (!logFlag) return;
  logFlag = false;

  int raw = analogRead(sensorPin);
  float voltage = raw * (5.0f / 16383.0f);

  RTCTime now;
  RTC.getTime(now);

  if (eepromAddr + sizeof(float) < EEPROM.length()) {
    EEPROM.put(eepromAddr, voltage);
    eepromAddr += sizeof(float);
  }

  Serial.print(now.getHour()); Serial.print(":");
  Serial.print(now.getMinutes()); Serial.print(":");
  Serial.print(now.getSeconds());
  Serial.print(" → "); Serial.print(voltage, 3);
  Serial.print(" V (EEPROM:");
  Serial.print(eepromAddr); Serial.println(")");
}
