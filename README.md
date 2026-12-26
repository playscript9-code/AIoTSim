# 피지컬AI 수업 트레이닝 교실

학생이 웹 주소로 접속해 쓰는 수업 자료입니다. GitHub Pages로 배포합니다.

## 폴더 구조

```
AIoTSim/                 ← 저장소 맨 위
├─ index.html               트레이닝 교실 (학생 첫 화면, 실습 파일 내려받기 포함)
├─ .nojekyll                GitHub Pages가 파일을 그대로 올리게 하는 빈 파일
├─ README.md                이 문서
└─ ai-pilot/                AI 파일럿 실습
   ├─ index.html            시작하기 (실습 순서, 복사용 수식, 프롬프트)
   ├─ game.html             AI 파일럿 게임 (4~5차시)
   ├─ training.html         예전 주소용. 트레이닝 교실(맨 위 index.html)로 자동 이동
   └─ sketches/
      ├─ 01_LED/01_LED.ino
      ├─ 02_ServoCenter/02_ServoCenter.ino
      ├─ 03_Buzzer/03_Buzzer.ino
      ├─ 04_NeoPixel/04_NeoPixel.ino
      └─ GameController/GameController.ino
```

## 접속 주소 (저장소 이름이 AIoTSim일 때)

| 페이지 | 주소 |
|---|---|
| 트레이닝 교실 (학생 첫 화면) | `https://playscript9-code.github.io/AIoTSim/` |
| AI 파일럿 시작하기 | `https://playscript9-code.github.io/AIoTSim/ai-pilot/` |
| AI 파일럿 게임 | `https://playscript9-code.github.io/AIoTSim/ai-pilot/game.html` |


## 새 프로젝트 추가

`ai-pilot`과 같은 높이에 프로젝트마다 폴더를 하나씩 만듭니다. 폴더 이름은 영문 소문자와 하이픈만 씁니다.

```
AIoTSim/
├─ index.html
├─ ai-pilot/
├─ data-analysis/     데이터 분석 (예정)
│  └─ index.html      폴더마다 첫 페이지는 index.html
└─ ai-ethics/         AI 윤리 (예정)
   └─ index.html
```

1. 새 폴더를 만들고 그 프로젝트의 첫 페이지를 `index.html`로 둡니다.
2. 맨 위 `index.html`(트레이닝 교실)의 「실습 페이지와 내려받기」 칸이나 위쪽 링크 줄에 새 폴더로 가는 링크를 추가합니다. 예: `<a href="data-analysis/index.html">데이터 분석</a>`
3. 폴더 안의 링크는 상대 경로(`game.html`, `sketches/…`)로 써서 다른 폴더와 섞이지 않게 합니다.


