#pragma once

#include <string>

// 이미지에서 글자를 읽어 UTF-8로 돌려준다. 실패하면 std::runtime_error를 던진다.
// boxesPath를 주면 글자 후보 영역을 표시한 이미지를 그 경로에 저장한다.
std::string recognizeText(const std::string& imagePath, const std::string& boxesPath = "");
