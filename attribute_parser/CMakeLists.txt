cmake_minimum_required(VERSION 3.10.0)
project(attribute_parser VERSION 0.1.0 LANGUAGES C CXX)

add_executable(attribute_parser main.cpp)

target_compile_features(attribute_parser PRIVATE cxx_std_20)
