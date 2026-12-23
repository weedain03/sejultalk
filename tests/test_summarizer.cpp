#include "summarizer.h"

#include <cstdlib>
#include <iostream>

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            std::cerr << __LINE__ << "번째 줄 실패: " #condition << "\n";   \
            std::exit(1);                                                   \
        }                                                                   \
    } while (0)

using Sentences = std::vector<std::string>;

int main() {
    // 문장 분리
    CHECK(splitSentences("").empty());
    CHECK(splitSentences(" \n . ! ").empty());
    CHECK((splitSentences("첫 문장이다.  둘째\n문장이다! 셋째인가?") ==
           Sentences{"첫 문장이다.", "둘째 문장이다!", "셋째인가?"}));
    CHECK((splitSentences("정확도는 3.5점이다. 끝") == Sentences{"정확도는 3.5점이다.", "끝"}));
    CHECK((splitSentences("붙여 썼다.다음 문장이다.") == Sentences{"붙여 썼다.", "다음 문장이다."}));
    CHECK((splitSentences("잠깐... 기다려.") == Sentences{"잠깐...", "기다려."}));
    CHECK((splitSentences("파일은 main.cpp이다. 끝.") == Sentences{"파일은 main.cpp이다.", "끝."}));

    // 반복되는 문장보다 정보가 많은 문장을 고르고, 원래 순서를 지킨다.
    const std::string text =
        "로봇은 로봇이다. 로봇은 창고에서 짐을 옮긴다. 로봇은 로봇이다. "
        "라이다는 장애물까지 거리를 잰다. 로봇은 로봇이다. 경로 계획은 충돌 없는 길을 찾는다.";
    CHECK((summarize(text) == Sentences{"로봇은 창고에서 짐을 옮긴다.",
                                        "라이다는 장애물까지 거리를 잰다.",
                                        "경로 계획은 충돌 없는 길을 찾는다."}));
    CHECK(summarize(text, 1).size() == 1);

    // 문장이 적으면 그대로 돌려준다.
    CHECK((summarize("하나뿐이다.") == Sentences{"하나뿐이다."}));

    std::cout << "모든 테스트 통과\n";
}
