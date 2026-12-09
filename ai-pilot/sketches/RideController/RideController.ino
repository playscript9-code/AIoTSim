// 롤러코스터 라이드 전용 스케치 (ride.html과 함께 사용)
// ride.html이 0.1초마다 보내는 좌석 각도를 받아 서보 A, B, C를 "부드럽게" 따라가게 합니다.
//
// 받는 명령 (한 줄에 하나)
//   PING          → "OK PING"
//   ARM           → 서보 제어 시작, "OK ARM"
//   STOP          → 세 서보 90도, 모터 비활성, LED 끄기, "OK STOP"
//   M,A,B,C,모드  → 목표 각도. 모드 0 달리는 중(파랑) / 2 낙하·언덕(초록 + 삑)
//   L,숫자        → 움직임 한계 바꾸기 (10~30도). 전원을 켤 때마다 10도로 시작
// 안전장치
//   - 90±10도 밖으로는 움직이지 않음 (서보 단독 시험 때만 L 명령으로 최대 ±30도)
//   - 한 번에 1도씩만 움직여서 갑자기 꺾이지 않음
//   - 1.5초 동안 명령이 없으면 90도로 돌아감
//
// 수업에서 확인하는 것은 아래 핀 두 줄뿐입니다.

#include <Servo.h>
#include <Adafruit_NeoPixel.h>

// ───── 핀 설정 ─────
// [지금] 직코베이직 보드로 테스트 중인 값
//   직코베이직: 서보 포트 D8·D9, 내장 피에조부저 D6, 네오픽셀 D7
const byte SERVO_PINS[3] = {8, 10, 9};     // A: 앞 D8, B: 뒤왼쪽 D10, C: 뒤오른쪽 D9 (직코 서보 포트)
const byte BUZZER_PIN = 6, PIXEL_PIN = 7;  // 부저 D6 (직코 내장), 네오픽셀 D7

// [교안 · 아두이노 UNO 수업용] 수업 전에 위 두 줄을 아래 두 줄로 바꾸세요
// const byte SERVO_PINS[3] = {8, 10, 11};    // A: 앞 D8, B: 뒤왼쪽 D10, C: 뒤오른쪽 D11
// const byte BUZZER_PIN = 9, PIXEL_PIN = 7;  // 부저 D9, 네오픽셀 D7

const byte NUM_PIXELS = 4;
const int CENTER = 90;
int limitDeg = 10;                         // 90±10도 안전 한계 (L 명령으로 10~30)
const unsigned long STEP_MS = 15;          // 15ms마다 1도씩 목표로 다가감
const unsigned long TIMEOUT_MS = 1500;

Servo servo[3];
Adafruit_NeoPixel pixels(NUM_PIXELS, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

bool armed = false, attached = false, active = false;
int current[3] = {90, 90, 90};             // 지금 서보 각도
int target[3]  = {90, 90, 90};             // 가야 할 각도
unsigned long lastCmd = 0, lastStep = 0, flashUntil = 0;

char buf[40];
byte len = 0;

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  for (byte i = 0; i < NUM_PIXELS; i++) pixels.setPixelColor(i, pixels.Color(r, g, b));
  pixels.show();
}

void goCenter() {
  for (byte i = 0; i < 3; i++) target[i] = CENTER;
}

void handle(char *s) {
  if (strcmp(s, "PING") == 0) { Serial.println(F("OK PING")); return; }

  if (strcmp(s, "ARM") == 0) {
    if (!attached) {
      for (byte i = 0; i < 3; i++) {
        servo[i].write(CENTER);
        servo[i].attach(SERVO_PINS[i]);
        current[i] = CENTER;
      }
      attached = true;
    }
    armed = true;
    Serial.println(F("OK ARM"));
    return;
  }

  if (strcmp(s, "STOP") == 0) {
    armed = false;
    active = false;
    goCenter();
    noTone(BUZZER_PIN);
    setColor(0, 0, 0);
    Serial.println(F("OK STOP"));
    return;
  }

  if (s[0] == 'L' && s[1] == ',') {          // 움직임 한계 바꾸기
    limitDeg = constrain(atoi(s + 2), 10, 30);
    Serial.print(F("OK LIMIT "));
    Serial.println(limitDeg);
    return;
  }

  if (s[0] == 'M' && s[1] == ',') {
    int v[4];
    byte n = 0;
    char *tok = strtok(s + 2, ",");
    while (tok != NULL && n < 4) { v[n++] = atoi(tok); tok = strtok(NULL, ","); }
    if (n != 4) { Serial.println(F("ERR")); return; }

    lastCmd = millis();
    if (!active) { active = true; setColor(0, 0, 255); }   // 달리는 중: 파랑
    if (armed) {
      for (byte i = 0; i < 3; i++) target[i] = constrain(v[i], CENTER - limitDeg, CENTER + limitDeg);
    }
    if (v[3] == 2) {                                         // 낙하·언덕: 초록 + 삑
      tone(BUZZER_PIN, 880, 120);
      setColor(0, 255, 0);
      flashUntil = millis() + 400;
    }
    return;
  }
  Serial.println(F("ERR"));
}

void setup() {
  Serial.begin(9600);
  pixels.begin();
  pixels.setBrightness(30);
  setColor(0, 0, 0);
  Serial.println(F("READY"));
}

void loop() {
  // 1) 명령 한 줄씩 읽기
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (len > 0) { buf[len] = '\0'; handle(buf); len = 0; }
    } else if (len < sizeof(buf) - 1) {
      buf[len++] = ch;
    } else {
      len = 0;
    }
  }

  // 2) 서보를 목표 각도로 1도씩 부드럽게
  if (attached && millis() - lastStep >= STEP_MS) {
    lastStep = millis();
    for (byte i = 0; i < 3; i++) {
      if (current[i] < target[i]) current[i]++;
      else if (current[i] > target[i]) current[i]--;
      servo[i].write(current[i]);
    }
  }

  // 3) 초록 불 잠깐 보여 준 뒤 파랑으로
  if (flashUntil != 0 && (long)(millis() - flashUntil) >= 0) {
    flashUntil = 0;
    if (active) setColor(0, 0, 255);
  }

  // 4) 안전장치: 1.5초 동안 명령이 없으면 가운데로, LED 끄기
  if (active && millis() - lastCmd > TIMEOUT_MS) {
    active = false;
    goCenter();
    setColor(0, 0, 0);
  }
}
