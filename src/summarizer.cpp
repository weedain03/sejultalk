#include "summarizer.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>
#include <numeric>
#include <set>
#include <sstream>

namespace {

bool isAscii(char c) { return static_cast<unsigned char>(c) < 0x80; }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
bool isSentenceEnd(char c) { return c == '.' || c == '!' || c == '?'; }

// 띄어쓰기로 단어를 나누고 문장부호를 뺀다. 한글(UTF-8)은 그대로 둔다.
std::vector<std::string> tokenize(const std::string& sentence) {
    std::string cleaned;
    for (char c : sentence) {
        if (!isAscii(c) || isDigit(c) || (c >= 'a' && c <= 'z')) cleaned += c;
        else if (c >= 'A' && c <= 'Z') cleaned += static_cast<char>(c - 'A' + 'a');
        else cleaned += ' ';
    }
    std::istringstream stream(cleaned);
    std::vector<std::string> words;
    for (std::string word; stream >> word;) words.push_back(word);
    return words;
}

}  // namespace

std::vector<std::string> splitSentences(const std::string& text) {
    std::vector<std::string> sentences;
    std::string current;

    auto flush = [&] {
        while (!current.empty() && current.back() == ' ') current.pop_back();
        if (!tokenize(current).empty()) sentences.push_back(current);
        current.clear();
    };

    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (isSpace(c)) {
            // 줄바꿈과 연속 공백은 공백 하나로 합친다.
            if (!current.empty() && current.back() != ' ') current += ' ';
            continue;
        }
        current += c;
        if (!isSentenceEnd(c)) continue;

        const char next = i + 1 < text.size() ? text[i + 1] : ' ';
        const bool decimal = c == '.' && i > 0 && isDigit(text[i - 1]) && isDigit(next);
        const bool inWord = c == '.' && isAscii(next) && std::isalnum(static_cast<unsigned char>(next));
        if (!decimal && !inWord && !isSentenceEnd(next)) flush();
    }
    flush();
    return sentences;
}

std::vector<double> scoreSentences(const std::vector<std::string>& sentences) {
    std::vector<std::vector<std::string>> documents;
    std::map<std::string, int> documentFrequency;
    for (const auto& sentence : sentences) {
        documents.push_back(tokenize(sentence));
        const std::set<std::string> unique(documents.back().begin(), documents.back().end());
        for (const auto& word : unique) ++documentFrequency[word];
    }

    std::vector<double> scores;
    for (const auto& words : documents) {
        std::map<std::string, int> termFrequency;
        for (const auto& word : words) ++termFrequency[word];

        double score = 0.0;
        for (const auto& [word, count] : termFrequency) {
            const double tf = static_cast<double>(count) / words.size();
            const double idf = std::log(static_cast<double>(documents.size()) / (documentFrequency[word] + 1));
            score += tf * idf;
        }
        scores.push_back(score);
    }
    return scores;
}

std::vector<std::string> summarize(const std::string& text, std::size_t count) {
    const auto sentences = splitSentences(text);
    if (sentences.size() <= count) return sentences;

    const auto scores = scoreSentences(sentences);
    std::vector<std::size_t> order(sentences.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::stable_sort(order.begin(), order.end(),
                     [&](std::size_t a, std::size_t b) { return scores[a] > scores[b]; });
    order.resize(count);
    std::sort(order.begin(), order.end());

    std::vector<std::string> summary;
    for (std::size_t index : order) summary.push_back(sentences[index]);
    return summary;
}
