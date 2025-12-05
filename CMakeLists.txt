cmake_minimum_required(VERSION 3.20)
project(laba4 VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(laba4_main src/main.cpp)
target_include_directories(laba4_main PRIVATE src/include)

option(BUILD_TESTS "Build tests" OFF)

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    FetchContent_MakeAvailable(googletest)
    
    add_executable(tests
        src/tests/test_main.cpp
    )
    
    target_include_directories(tests PRIVATE src/include)
    target_link_libraries(tests PRIVATE gtest_main gmock)
    
    enable_testing()
    add_test(NAME AllTests COMMAND tests)
endif()