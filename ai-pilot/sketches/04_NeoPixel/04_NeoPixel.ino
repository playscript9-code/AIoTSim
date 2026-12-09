// 3차시 네오픽셀 기초: LED 4개를 빨강, 초록, 파랑, 보라로 켜기
// 연결: 5V, GND, DI → D7
// 라이브러리 관리자에서 Adafruit NeoPixel을 먼저 설치합니다.
// 실습: LED 하나의 RGB 값(0~255)만 바꿔 다시 업로드해 보세요.

#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel pixels(4, 7, NEO_GRB + NEO_KHZ800);   // LED 4개, 데이터 핀 7번

void setup() {
  pixels.begin();
  pixels.setBrightness(30);                              // 밝기 0~255 중 30
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));      // 0번 빨강
  pixels.setPixelColor(1, pixels.Color(0, 255, 0));      // 1번 초록
  pixels.setPixelColor(2, pixels.Color(0, 0, 255));      // 2번 파랑
  pixels.setPixelColor(3, pixels.Color(80, 0, 80));      // 3번 보라
  pixels.show();                                         // 실제 LED에 반영
}

void loop() {}
