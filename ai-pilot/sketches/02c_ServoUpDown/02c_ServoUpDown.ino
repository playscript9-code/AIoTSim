// 2차시 더 해보기: 방향키 ↑↓로 서보 움직이기 (엠블록 블록과 같은 동작을 C로 만든 버전)
// 서보모터는 8번 핀 하나만 사용합니다.
//
// 엠블록 블록                          →  이 코드
//  [깃발 클릭] 각도 90, 서보 핀 8         →  setup()
//  [위화살표 받았을 때] 각도 + 10         →  'u'를 받으면 angle += 10
//  [아래화살표 받았을 때] 각도 - 5        →  'n'을 받으면 angle -= 5
//  [만약 각도 > 175 이면] 175로           →  if (angle > 175) angle = 175;
//  [만약 각도 < 5 이면] 5로               →  if (angle < 5) angle = 5;
//  [스페이스키 받았을 때] 각도 90         →  'c'를 받으면 angle = 90
//
// 키보드는 servo-updown.html 페이지가 읽어서 글자로 보내 줍니다.
//   ↑ → 'u'   ↓ → 'n'   Space → 'c'
// 주의: 5~175도는 서보를 따로 시험할 때만. 조립한 시뮬레이터에는 쓰지 마세요.

#include <Servo.h>

Servo servo;
const byte SERVO_PIN = 8;
int angle = 90;

void moveServo() {
  servo.write(angle);
  Serial.print("ANGLE=");
  Serial.println(angle);
}

void setup() {
  Serial.begin(9600);
  angle = 90;                  // 각도를 90으로 설정하기
  servo.attach(SERVO_PIN);
  moveServo();                 // 서보모터 핀 8번의 각도를 각도로 설정
}

void loop() {
  if (Serial.available()) {
    char ch = Serial.read();

    if (ch == 'u') {           // 위화살표를 받았을 때
      angle = angle + 10;
      if (angle > 175) angle = 175;
      moveServo();
    }
    if (ch == 'n') {           // 아래화살표를 받았을 때
      angle = angle - 5;
      if (angle < 5) angle = 5;
      moveServo();
    }
    if (ch == 'c') {           // 스페이스키를 받았을 때
      angle = 90;
      moveServo();
    }
  }
}
