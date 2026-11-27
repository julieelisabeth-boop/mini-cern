cmake_minimum_required(VERSION 3.20)

project(mini-cern LANGUAGES CXX)

# Build with optimisation unless something else is asked for. Without it the code runs many times slower
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(minicern src/Particle.cpp src/Event.cpp src/Generator.cpp src/CsvWriter.cpp src/MeasuredParticle.cpp src/MeasuredEvent.cpp src/Detector.cpp src/MeasuredCsvWriter.cpp src/Histogram.cpp src/MeasuredCsvReader.cpp src/EventFeatures.cpp src/HdcEncoder.cpp src/HdcFilter.cpp) 
target_include_directories(minicern PUBLIC include)

add_executable(generate apps/generate.cpp)
target_link_libraries(generate PRIVATE minicern)

add_executable(analyze apps/analyze.cpp)
target_link_libraries(analyze PRIVATE minicern)

add_executable(hdc_scores apps/hdc_scores.cpp)
target_link_libraries(hdc_scores PRIVATE minicern)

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

add_executable(test_csvwriter tests/test_csvwriter.cpp)
target_link_libraries(test_csvwriter PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_csvwriter)

add_executable(test_measureparticle tests/test_measureparticle.cpp)
target_link_libraries(test_measureparticle PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_measureparticle)

add_executable(test_measuredevent tests/test_measuredevent.cpp)
target_link_libraries(test_measuredevent PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_measuredevent)

add_executable(test_detector tests/test_detector.cpp)
target_link_libraries(test_detector PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_detector)

add_executable(test_measuredcsvwriter tests/test_measuredcsvwriter.cpp)
target_link_libraries(test_measuredcsvwriter PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_measuredcsvwriter)

add_executable(test_histogram tests/test_histogram.cpp)
target_link_libraries(test_histogram PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_histogram)

add_executable(test_measuredcsvreader tests/test_measuredcsvreader.cpp)
target_link_libraries(test_measuredcsvreader PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_measuredcsvreader)

add_executable(test_eventfeatures tests/test_eventfeatures.cpp)
target_link_libraries(test_eventfeatures PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_eventfeatures)

add_executable(test_hdcencoder tests/test_hdcencoder.cpp)
target_link_libraries(test_hdcencoder PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_hdcencoder)

add_executable(test_hdcfilter tests/test_hdcfilter.cpp)
target_link_libraries(test_hdcfilter PRIVATE minicern GTest::gtest_main)
gtest_discover_tests(test_hdcfilter)
