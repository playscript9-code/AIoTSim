// 2차시 더 해보기: 키 명령으로 서보 A, B, C 움직이기
// 노트북이 보내는 글자 하나로 서보를 움직입니다.
//   1 / 2 / 3 : 움직일 서보 고르기 (A, B, C)
//   a / d     : 고른 서보를 5도씩 왼쪽 / 오른쪽으로
//   c         : 세 서보 모두 90도 가운데로
//   w / n     : 움직임 범위 넓게(90±30도, 조립 전) / 좁게(90±5도, 조립 후)
//
// 방향키로 바로 움직이려면: 업로드 → 시리얼 모니터를 닫고 → servo.html 페이지에서 연결
// 시리얼 모니터로 해 보려면: 9600 baud에서 d 입력 후 Enter (Enter를 눌러야 보내져요)

#include <Servo.h>

Servo motor[3];
const byte PINS[3] = {8, 10, 11};      // A: D8, B: D10, C: D11
const char NAMES[3] = {'A', 'B', 'C'};
const int CENTER = 90;
const int STEP = 5;                    // 한 번에 움직이는 각도

int angle[3] = {90, 90, 90};
byte sel = 0;                          // 지금 고른 서보 (0=A, 1=B, 2=C)
int limit = 5;                         // 처음에는 좁은 범위로 시작 (안전)

void report() {
  // 예: A=90 B=95 C=90 SEL=B LIMIT=5
  for (byte i = 0; i < 3; i++) {
    Serial.print(NAMES[i]);
    Serial.print('=');
    Serial.print(angle[i]);
    Serial.print(' ');
  }
  Serial.print("SEL=");
  Serial.print(NAMES[sel]);
  Serial.print(" LIMIT=");
  Serial.println(limit);
}

void apply() {
  for (byte i = 0; i < 3; i++) {
    angle[i] = constrain(angle[i], CENTER - limit, CENTER + limit);
    motor[i].write(angle[i]);
  }
  report();
}

void setup() {
  Serial.begin(9600);
  for (byte i = 0; i < 3; i++) {
    motor[i].write(CENTER);          // 먼저 90도로 정하고
    motor[i].attach(PINS[i]);        // 제어 시작
  }
  report();
}

void loop() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '1' || ch == '2' || ch == '3') { sel = ch - '1'; report(); }
    else if (ch == 'a') { angle[sel] -= STEP; apply(); }
    else if (ch == 'd') { angle[sel] += STEP; apply(); }
    else if (ch == 'c') { for (byte i = 0; i < 3; i++) angle[i] = CENTER; apply(); }
    else if (ch == 'w') { limit = 30; report(); }
    else if (ch == 'n') { limit = 5; apply(); }
    // 줄바꿈 같은 다른 글자는 무시
  }
}
