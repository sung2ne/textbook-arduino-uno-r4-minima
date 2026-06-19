extern unsigned int __heap_start;
extern void *__brkval;

int freeMemory() {
  int v;
  return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  Serial.print("초기 여유 메모리: ");
  Serial.print(freeMemory());
  Serial.println(" bytes");
}

int bigArray[1000];  // 전역 배열 선언 시 메모리 변화 확인

void loop() {
  Serial.print("현재 여유 메모리: ");
  Serial.print(freeMemory());
  Serial.println(" bytes");
  delay(1000);
}
