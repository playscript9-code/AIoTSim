// 3차시 부저 기초: 660Hz와 440Hz를 한 번씩 울리기
// 연결: 부저 → D9, GND (tone()을 쓰는 수동 부저)
// 업로드하거나 리셋할 때 한 번만 울립니다. 다시 들으려면 Reset 버튼을 누르세요.

const byte BUZZER = 9;

void setup() {
  tone(BUZZER, 660, 150);   // 660Hz를 150ms 동안
  delay(300);
  tone(BUZZER, 440, 150);   // 440Hz를 150ms 동안
  delay(300);
  noTone(BUZZER);           // 소리 끄기
}

void loop() {}
