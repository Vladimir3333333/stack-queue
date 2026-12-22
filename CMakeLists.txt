cmake_minimum_required(VERSION 3.20)

option(BUILD_GMOCK "Builds the googlemock subproject" OFF)
option(BUILD_SAMPLES "Builds the interactive sample" ON)

project(stack_queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

set(MP2_LIBRARY "stack_queue")
set(MP2_TESTS "test_stack_queue")
set(MP2_INCLUDES "${PROJECT_SOURCE_DIR}/include")

add_subdirectory(include)

if(BUILD_SAMPLES)
  add_subdirectory(samples)
endif()

if(BUILD_TESTING)
  add_subdirectory("${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
  add_subdirectory(test)
endif()

message(STATUS "")
message(STATUS "General configuration for ${PROJECT_NAME}")
message(STATUS "======================================")
message(STATUS "")
message(STATUS "   Configuration: ${CMAKE_BUILD_TYPE}")
message(STATUS "   C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "   Tests: ${BUILD_TESTING}")
message(STATUS "   Samples: ${BUILD_SAMPLES}")
message(STATUS "")
