cmake_minimum_required(VERSION 3.10.0)
project(attribute_parser VERSION 0.1.0 LANGUAGES C CXX)

add_library(attribute_parser_core attribute_parser.cpp)
target_compile_features(attribute_parser_core PUBLIC cxx_std_20)

add_executable(attribute_parser main.cpp)
target_link_libraries(attribute_parser PRIVATE attribute_parser_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(attribute_parser_tests tests.cpp)
    target_link_libraries(attribute_parser_tests PRIVATE attribute_parser_core)
    add_test(NAME attribute_parser_tests COMMAND attribute_parser_tests)
endif()
