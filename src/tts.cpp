#include "tts.h"

#include <cerrno>
#include <cstdlib>
#include <stdexcept>

#include <sys/wait.h>
#include <unistd.h>

// 셸을 거치지 않고 실행하므로 글에 따옴표나 특수문자가 있어도 안전하다.
void saveSpeech(const std::string& text, const std::string& outputPath) {
    const pid_t pid = fork();
    if (pid < 0) throw std::runtime_error("음성 변환을 시작할 수 없습니다.");
    if (pid == 0) {
        const char* python = std::getenv("SEJULTALK_PYTHON");
        if (!python) python = "python3";
        execlp(python, python, TTS_SCRIPT, text.c_str(), outputPath.c_str(), static_cast<char*>(nullptr));
        _exit(127);
    }
    int status = 0;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) throw std::runtime_error("음성 변환 결과를 확인할 수 없습니다.");
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        throw std::runtime_error("음성을 만들지 못했습니다. gTTS 설치와 인터넷 연결을 확인하세요.");
    }
}
