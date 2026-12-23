#include "ocr.h"

#include <memory>
#include <stdexcept>
#include <vector>

#include <opencv2/features2d.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <tesseract/baseapi.h>

namespace {

constexpr double kScale = 1.5;  // 작은 글자를 잘 읽도록 확대하는 비율

void saveTextRegions(const cv::Mat& image, const cv::Mat& gray, const std::string& path) {
    cv::Mat binary;
    cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

    std::vector<std::vector<cv::Point>> regions;
    std::vector<cv::Rect> boxes;
    cv::MSER::create()->detectRegions(binary, regions, boxes);

    cv::Mat marked = image.clone();
    for (const auto& box : boxes) cv::rectangle(marked, box, cv::Scalar(0, 200, 0), 2);

    bool saved = false;
    try {
        saved = cv::imwrite(path, marked);
    } catch (const cv::Exception&) {
        // 지원하지 않는 확장자는 아래에서 함께 처리한다.
    }
    if (!saved) throw std::runtime_error("영역 이미지를 저장할 수 없습니다: " + path);
}

}  // namespace

std::string recognizeText(const std::string& imagePath, const std::string& boxesPath) {
    cv::Mat image = cv::imread(imagePath, cv::IMREAD_COLOR);
    if (image.empty()) throw std::runtime_error("이미지를 읽을 수 없습니다: " + imagePath);

    cv::resize(image, image, cv::Size(), kScale, kScale, cv::INTER_CUBIC);
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    if (!boxesPath.empty()) saveTextRegions(image, gray, boxesPath);

    tesseract::TessBaseAPI api;
    if (api.Init(nullptr, "kor") != 0) {
        throw std::runtime_error("Tesseract 한국어 데이터를 찾을 수 없습니다. tesseract-ocr-kor를 설치하세요.");
    }
    api.SetImage(gray.data, gray.cols, gray.rows, 1, static_cast<int>(gray.step));
    api.SetSourceResolution(300);
    const std::unique_ptr<char[]> text(api.GetUTF8Text());
    return text ? std::string(text.get()) : std::string();
}
