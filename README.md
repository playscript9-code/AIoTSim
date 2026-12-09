# 원주고 AIoT 피지컬AI 수업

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

## 배포 방법

1. GitHub에서 새 저장소 `AIoTSim`을 Public으로 만듭니다.
2. 이 폴더의 내용 전체(`.nojekyll` 포함)를 저장소 맨 위에 올립니다.
3. 저장소 Settings → Pages → Branch를 `main`, 폴더를 `/ (root)`로 정하고 Save.
4. 1~2분 뒤 위 주소로 접속해 확인합니다.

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

## 교육회사 실습 파일로 바꿀 때

`ai-pilot/game.html`과 `ai-pilot/sketches/GameController/GameController.ino`를 교육회사 파일로 바꿉니다. 파일 이름은 그대로 두거나, 바꾼다면 맨 위 `index.html`과 `ai-pilot/index.html`, `ai-pilot/game.html`의 링크도 함께 고칩니다. 교육회사 게임의 색상 모드 번호가 다르면 트레이닝 교실 4차시 표와 명령 해독기도 맞춥니다.

## 올리지 않는 것

교육회사 교안 PDF/PPTX, 엠블록 파일 등 원본 수업 자료는 공개 저장소에 올리지 않습니다.
