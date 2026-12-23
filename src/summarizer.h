#pragma once

#include <cstddef>
#include <string>
#include <vector>

// 글을 문장으로 나눈다. 소수점(3.5)에서는 나누지 않는다.
std::vector<std::string> splitSentences(const std::string& text);

// 문장마다 TF-IDF 점수를 계산한다. 문장 하나를 문서 하나로 본다.
std::vector<double> scoreSentences(const std::vector<std::string>& sentences);

// 점수가 높은 문장을 count개 골라 원래 순서대로 돌려준다.
std::vector<std::string> summarize(const std::string& text, std::size_t count = 3);
