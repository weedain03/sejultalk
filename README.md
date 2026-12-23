# 세 줄 톡: OCR 문서 요약기

이미지나 텍스트 파일의 한국어 글을 읽어 **중요한 세 문장으로 줄이고 음성으로 저장하는** 명령줄 프로그램입니다.

- **담당:** 이 저장소의 코드 (OCR, 요약, 음성 변환)
- **배경:** 2024년 오픈소스개발프로젝트 수업의 팀 프로젝트(팀 뚜벅이들). Windows 전용이던 코드를 2026년에 Linux에서 바로 빌드할 수 있게 다시 정리했습니다.
- **기술:** C++17, OpenCV, Tesseract OCR, CMake, Python(gTTS)

## 실행 예

```console
$ ./build/sejultalk samples/article.png
[읽은 글]
물류 창고에서 일하는 로봇이 빠르게 늘고 있다. 로봇은 무거운 짐을 옮기고
...
[요약]
- 로봇이 많아지면 좁은 통로에서 서로 길을 막는 문제가 생긴다.
- 관제 서버는 충돌 없는 경로를 계산해 이 문제를 해결한다.
- 한 업체는 관제 방식을 바꾼 뒤 작업 시간이 12.5% 줄었다고 밝혔다.
```

`--boxes`를 쓰면 글자 후보 영역을 표시한 이미지도 저장합니다.

![글자 후보 영역을 초록 상자로 표시한 예시 이미지](docs/text_regions.png)

## 설치

Ubuntu 24.04에서 확인했습니다.

```bash
sudo apt install build-essential cmake pkg-config libopencv-dev libtesseract-dev tesseract-ocr-kor

git clone https://github.com/weedain03/final_code.git
cd final_code
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

음성 기능을 쓰려면 gTTS도 설치합니다.

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

## 사용법

```bash
./build/sejultalk                                      # 메뉴로 실행
./build/sejultalk samples/article.txt                  # 텍스트 파일 요약
./build/sejultalk samples/article.png --boxes out.png  # 이미지 요약, 글자 영역 저장
./build/sejultalk samples/article.txt --tts out.mp3    # 요약을 음성으로 저장
./build/sejultalk --text "요약할 글" -n 1               # 직접 입력, 문장 수 지정
```

`--tts`는 요약한 문장을 Google 번역 음성 서비스로 보냅니다. 민감한 문서에는 쓰지 마세요.

## 동작 과정

```mermaid
flowchart LR
    A[이미지] --> B[Tesseract OCR]
    B --> D[문장 분리]
    C[텍스트] --> D
    D --> E[TF-IDF 점수]
    E --> F[상위 문장 선택]
    F --> G[음성 저장]
```

1. **글자 인식:** 이미지를 1.5배로 확대하고 흑백으로 바꾼 뒤 Tesseract 한국어 모델로 읽습니다.
2. **문장 분리:** 마침표, 물음표, 느낌표에서 나눕니다. `12.5` 같은 소수에서는 나누지 않습니다.
3. **점수 계산:** 문장 하나를 문서 하나로 보고 단어마다 TF-IDF를 구해 더합니다. 다른 문장에 없는 단어가 많을수록 점수가 높습니다.
4. **문장 선택:** 점수가 높은 문장을 고른 뒤 원래 글의 순서로 보여 줍니다.

요약 알고리즘은 외부 라이브러리 없이 [`src/summarizer.cpp`](src/summarizer.cpp)에 직접 구현했습니다.

## 코드 구조

| 경로 | 내용 |
|---|---|
| `src/main.cpp` | 명령줄 옵션과 메뉴 |
| `src/ocr.cpp` | 이미지 전처리, 글자 인식, 영역 표시 |
| `src/summarizer.cpp` | 문장 분리, TF-IDF, 문장 선택 |
| `src/tts.cpp`, `scripts/text_to_speech.py` | 음성 저장 |
| `tests/test_summarizer.cpp` | 요약 기능 테스트 |

## 한계

- 띄어쓰기로 단어를 나눠서 "로봇은"과 "로봇이"를 다른 단어로 셉니다. 형태소 분석기를 쓰면 나아집니다.
- 새로운 단어가 많은 문장을 고르는 방식이라, 글의 주제를 되풀이하는 핵심 문장을 놓칠 수 있습니다.
- 문장을 새로 쓰지 않고 원문에서 골라 냅니다.
