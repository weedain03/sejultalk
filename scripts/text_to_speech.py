"""한국어 글을 mp3로 저장한다. 사용법: text_to_speech.py <글> <저장 경로>"""
import sys


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__, file=sys.stderr)
        return 2
    try:
        from gtts import gTTS

        gTTS(text=sys.argv[1], lang="ko").save(sys.argv[2])
    except Exception as error:
        print(f"음성 변환 오류: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
