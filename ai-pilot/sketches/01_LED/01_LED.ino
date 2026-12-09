// 1차시 첫 스케치: UNO 보드의 L LED(13번 핀) 깜박이기
// 외부 LED는 연결하지 않습니다.
// 실습: 두 delay(500)을 모두 delay(1000)으로 바꾸고 다시 업로드해 보세요.

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);     // 내장 LED 핀을 출력으로 설정
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // LED 켜기
  delay(500);                       // 0.5초 기다리기
  digitalWrite(LED_BUILTIN, LOW);   // LED 끄기
  delay(500);                       // 0.5초 기다리기
}
