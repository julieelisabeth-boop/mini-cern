cmake_minimum_required(VERSION 3.20)

project(mini-cern LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(minicern src/Particle.cpp src/Event.cpp src/Generator.cpp)    
target_include_directories(minicern PUBLIC include)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(test_particle tests/test_particle.cpp)
target_link_libraries(test_particle PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_particle)

add_executable(test_event tests/test_event.cpp)
target_link_libraries(test_event PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_event)

add_executable(test_generator tests/test_generator.cpp)
target_link_libraries(test_generator PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_generator)
