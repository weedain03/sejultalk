#include <algorithm>
#include <cctype>
#include <exception>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

#include "ocr.h"
#include "summarizer.h"
#include "tts.h"

namespace {

struct Options {
    std::string input;
    std::string text;
    std::string speechPath;
    std::string boxesPath;
    std::size_t count = 3;
    bool help = false;
};

void printUsage() {
    std::cout << "세 줄 톡: 이미지나 글을 짧게 요약합니다.\n\n"
                 "사용법\n"
                 "  sejultalk                    메뉴로 실행\n"
                 "  sejultalk <파일>             이미지(png, jpg 등) 또는 텍스트 파일 요약\n"
                 "  sejultalk --text \"글\"        입력한 글 요약\n\n"
                 "옵션\n"
                 "  -n <개수>          요약할 문장 수 (기본 3)\n"
                 "  --tts <파일.mp3>   요약을 음성으로 저장 (인터넷 필요)\n"
                 "  --boxes <파일.png> 글자 후보 영역을 표시한 이미지 저장\n"
                 "  -h, --help         도움말\n";
}

Options parseArguments(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto value = [&]() -> std::string {
            if (i + 1 >= argc) throw std::invalid_argument(arg + " 뒤에 값이 필요합니다.");
            return argv[++i];
        };
        if (arg == "-h" || arg == "--help") options.help = true;
        else if (arg == "--text") options.text = value();
        else if (arg == "--tts") options.speechPath = value();
        else if (arg == "--boxes") options.boxesPath = value();
        else if (arg == "-n") {
            const std::string number = value();
            const bool digits = !number.empty() && number.size() <= 4 &&
                                std::all_of(number.begin(), number.end(), [](char c) { return c >= '0' && c <= '9'; });
            options.count = digits ? std::stoul(number) : 0;
            if (options.count == 0) throw std::invalid_argument("-n에는 1 이상의 숫자를 넣으세요.");
        }
        else if (!arg.empty() && arg[0] == '-') throw std::invalid_argument("알 수 없는 옵션입니다: " + arg);
        else if (options.input.empty()) options.input = arg;
        else throw std::invalid_argument("파일은 하나만 넣을 수 있습니다.");
    }
    return options;
}

bool isImage(const std::string& path) {
    const auto dot = path.find_last_of('.');
    if (dot == std::string::npos) return false;
    std::string extension = path.substr(dot + 1);
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    for (const char* known : {"png", "jpg", "jpeg", "bmp", "tif", "tiff", "webp"}) {
        if (extension == known) return true;
    }
    return false;
}

std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("파일을 열 수 없습니다: " + path);
    std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (file.bad() || (text.empty() && !file.eof())) throw std::runtime_error("파일을 읽을 수 없습니다: " + path);
    if (text.rfind("\xEF\xBB\xBF", 0) == 0) text.erase(0, 3);  // UTF-8 BOM
    return text;
}

void run(const Options& options) {
    std::string text = options.text;
    if (!options.input.empty()) {
        if (isImage(options.input)) {
            text = recognizeText(options.input, options.boxesPath);
            std::cout << "[읽은 글]\n" << text << "\n";
        } else {
            text = readFile(options.input);
        }
    }

    const auto summary = summarize(text, options.count);
    if (summary.empty()) throw std::runtime_error("요약할 글이 없습니다.");

    std::cout << "[요약]\n";
    std::string speech;
    for (const auto& sentence : summary) {
        std::cout << "- " << sentence << "\n";
        speech += sentence + " ";
    }
    if (!options.speechPath.empty()) {
        std::cout.flush();
        saveSpeech(speech, options.speechPath);
        std::cout << "\n음성을 저장했습니다: " << options.speechPath << "\n";
    }
}

int runMenu() {
    std::string line;
    while (true) {
        std::cout << "\n=== 세 줄 톡 ===\n1. 이미지 또는 텍스트 파일\n2. 직접 입력\n0. 종료\n선택: " << std::flush;
        if (!std::getline(std::cin, line) || line == "0") return 0;
        if (line != "1" && line != "2") {
            std::cout << "1, 2, 0 중에서 고르세요.\n";
            continue;
        }

        Options options;
        std::cout << (line == "1" ? "파일 경로: " : "요약할 글: ") << std::flush;
        std::string& target = line == "1" ? options.input : options.text;
        if (!std::getline(std::cin, target)) return 0;
        try {
            run(options);
        } catch (const std::exception& error) {
            std::cerr << "오류: " << error.what() << "\n";
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 1) return runMenu();
    try {
        const Options options = parseArguments(argc, argv);
        if (options.help) {
            printUsage();
            return 0;
        }
        if (options.input.empty() == options.text.empty()) {
            throw std::invalid_argument("파일이나 --text 중 하나를 넣으세요.");
        }
        if (!options.boxesPath.empty() && !isImage(options.input)) {
            throw std::invalid_argument("--boxes는 이미지에만 쓸 수 있습니다.");
        }
        run(options);
    } catch (const std::invalid_argument& error) {
        std::cerr << "오류: " << error.what() << "\n도움말: sejultalk --help\n";
        return 2;
    } catch (const std::exception& error) {
        std::cerr << "오류: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
