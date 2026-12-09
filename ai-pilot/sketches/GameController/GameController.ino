// 4~5차시 통합 스케치: AI 파일럿 게임과 교구 연결
// 노트북의 AI_파일럿_게임.html이 USB(9600 baud)로 보내는 문자 명령을 받아
// 서보 3개, 네오픽셀 4개, 부저를 제어합니다.
//
// 받는 명령 (한 줄에 하나, 끝은 줄바꿈)
//   PING          응답 확인        → "OK PING"
//   ARM           모터 활성        → "OK ARM"
//   STOP          90도 중립 복귀, 모터 비활성, LED 끄기 → "OK STOP"
//   M,A,B,C,모드  A/B/C 목표 각도와 상태 모드
//                 모드 0 일반 조종(파랑) / 1 AI 조종(보라)
//                      2 통과(초록 + 660Hz 80ms) / 3 충돌(빨강 + 220Hz 100ms)
// 안전장치: 1.5초 동안 M 명령이 끊기면 서보를 90도로 돌리고 LED를 끕니다.
//
// 수업에서 확인하는 것은 아래 핀 두 줄뿐입니다. 나머지는 바꾸지 않습니다.

#include <Servo.h>
#include <Adafruit_NeoPixel.h>

const byte SERVO_PINS[3]={8,10,11};
const byte BUZZER_PIN=9, PIXEL_PIN=7;

const byte NUM_PIXELS = 4;
const int CENTER = 90;                 // 중립 각도
const int LIMIT = 10;                  // 안전 한계: 90±10도 밖으로는 절대 움직이지 않음
const unsigned long TIMEOUT_MS = 1500; // 명령이 끊겼다고 보는 시간
const unsigned long FLASH_MS = 300;    // 통과/충돌 색을 보여 주는 시간

Servo servo[3];
Adafruit_NeoPixel pixels(NUM_PIXELS, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

bool armed = false;       // 모터 활성 여부
bool attached = false;    // 서보 제어 시작 여부
bool active = false;      // 최근에 M 명령을 받고 있는지
int baseMode = -1;        // 평소 색 (0 파랑, 1 보라, -1 꺼짐)
int shownMode = -2;       // 지금 LED에 보이는 색
unsigned long lastCmd = 0;
unsigned long flashUntil = 0;

char buf[40];
byte len = 0;

void setColor(int mode) {
  uint32_t c = 0;
  if (mode == 0) c = pixels.Color(0, 0, 255);
  else if (mode == 1) c = pixels.Color(120, 0, 160);
  else if (mode == 2) c = pixels.Color(0, 255, 0);
  else if (mode == 3) c = pixels.Color(255, 0, 0);
  for (byte i = 0; i < NUM_PIXELS; i++) pixels.setPixelColor(i, c);
  pixels.show();
  shownMode = mode;
}

void centerServos() {
  if (!attached) return;
  for (byte i = 0; i < 3; i++) servo[i].write(CENTER);
}

void handle(char *s) {
  if (strcmp(s, "PING") == 0) {
    Serial.println(F("OK PING"));
    return;
  }
  if (strcmp(s, "ARM") == 0) {
    if (!attached) {
      for (byte i = 0; i < 3; i++) {
        servo[i].write(CENTER);        // 먼저 90도로 정하고
        servo[i].attach(SERVO_PINS[i]); // 제어 시작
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
    centerServos();
    baseMode = -1;
    flashUntil = 0;
    noTone(BUZZER_PIN);
    setColor(-1);
    Serial.println(F("OK STOP"));
    return;
  }
  if (s[0] == 'M' && s[1] == ',') {
    int v[4];
    byte n = 0;
    char *tok = strtok(s + 2, ",");
    while (tok != NULL && n < 4) {
      v[n++] = atoi(tok);
      tok = strtok(NULL, ",");
    }
    if (n != 4) {
      Serial.println(F("ERR"));
      return;
    }
    lastCmd = millis();
    active = true;
    if (armed && attached) {
      for (byte i = 0; i < 3; i++) {
        servo[i].write(constrain(v[i], CENTER - LIMIT, CENTER + LIMIT));
      }
    }
    int m = v[3];
    if (m == 2) {
      tone(BUZZER_PIN, 660, 80);
      setColor(2);
      flashUntil = millis() + FLASH_MS;
    } else if (m == 3) {
      tone(BUZZER_PIN, 220, 100);
      setColor(3);
      flashUntil = millis() + FLASH_MS;
    } else {
      baseMode = m;
      if (flashUntil == 0 && shownMode != m) setColor(m);
    }
    return;
  }
  Serial.println(F("ERR"));
}

void setup() {
  Serial.begin(9600);
  pixels.begin();
  pixels.setBrightness(30);
  setColor(-1);
  Serial.println(F("READY"));
}

void loop() {
  // 1) 들어온 글자를 한 줄씩 모아 처리
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (len > 0) {
        buf[len] = '\0';
        handle(buf);
        len = 0;
      }
    } else if (len < sizeof(buf) - 1) {
      buf[len++] = ch;
    } else {
      len = 0;  // 너무 긴 줄은 버림
    }
  }

  // 2) 통과/충돌 색을 잠깐 보여 준 뒤 평소 색으로
  if (flashUntil != 0 && (long)(millis() - flashUntil) >= 0) {
    flashUntil = 0;
    setColor(baseMode);
  }

  // 3) 안전장치: 1.5초 동안 명령이 없으면 중립 복귀, LED 끄기
  if (active && millis() - lastCmd > TIMEOUT_MS) {
    active = false;
    centerServos();
    baseMode = -1;
    flashUntil = 0;
    setColor(-1);
  }
}
