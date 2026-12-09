// 2차시 조립 전: 서보 A, B, C를 90도 기준 위치로 맞추기
// 사용법: 업로드 → 시리얼 모니터 9600 baud → 소문자 c 전송 → 90도 확인 → 모니터 닫기

#include <Servo.h>

Servo motor[3];
const byte PINS[3] = {8, 10, 11};   // A: D8, B: D10, C: D11

void setup() {
  Serial.begin(9600);
  Serial.println("준비 완료. c를 보내면 서보를 90도로 맞춥니다.");
}

void loop() {
  if (Serial.available() && Serial.read() == 'c') {
    for (byte i = 0; i < 3; i++) {
      motor[i].write(90);           // 목표 위치를 90도로 정하고
      motor[i].attach(PINS[i]);     // 그 핀으로 제어 시작
    }
    Serial.println("A, B, C 서보를 90도로 맞췄습니다.");
  }
}