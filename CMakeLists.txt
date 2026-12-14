cmake_minimum_required(VERSION 3.18)
project(light_tts VERSION 0.1.0 LANGUAGES CXX)

add_executable(light-tts src/main.cpp)
target_compile_features(light-tts PRIVATE cxx_std_17)
target_compile_options(light-tts PRIVATE -Wall -Wextra -Wpedantic -O2)
install(TARGETS light-tts RUNTIME DESTINATION bin)
