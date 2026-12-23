#pragma once

#include <string>

// 글을 한국어 음성으로 바꿔 mp3로 저장한다. 실패하면 std::runtime_error를 던진다.
void saveSpeech(const std::string& text, const std::string& outputPath);
