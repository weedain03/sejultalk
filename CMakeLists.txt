cmake_minimum_required(VERSION 3.16)
project(sejultalk CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs features2d)
find_package(PkgConfig REQUIRED)
pkg_check_modules(TESSERACT REQUIRED IMPORTED_TARGET tesseract)

add_library(summarizer src/summarizer.cpp)
target_include_directories(summarizer PUBLIC src)

add_executable(sejultalk src/main.cpp src/ocr.cpp src/tts.cpp)
target_include_directories(sejultalk PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(sejultalk PRIVATE summarizer ${OpenCV_LIBS} PkgConfig::TESSERACT)
target_compile_definitions(sejultalk PRIVATE
  TTS_SCRIPT="${CMAKE_SOURCE_DIR}/scripts/text_to_speech.py")

enable_testing()
add_executable(test_summarizer tests/test_summarizer.cpp)
target_link_libraries(test_summarizer PRIVATE summarizer)
add_test(NAME summarizer COMMAND test_summarizer)
