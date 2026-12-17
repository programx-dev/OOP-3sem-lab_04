cmake_minimum_required(VERSION 3.20)
project(lab_04 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and LeakSanitizer" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_library(lab_04_lib
    src/shapes_3d.cpp
    src/collection.cpp
)
target_include_directories(lab_04_lib PUBLIC src)
target_compile_options(lab_04_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lab_04 src/main.cpp)
target_link_libraries(lab_04 PRIVATE lab_04_lib)
target_compile_options(lab_04 PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(lab_04_tests
        tests/test_shapes_3d.cpp
        tests/test_collection.cpp
    )
    target_link_libraries(lab_04_tests PRIVATE lab_04_lib GTest::gtest_main)
    target_compile_options(lab_04_tests PRIVATE -Wall -Wextra -Wpedantic)

    include(GoogleTest)
    gtest_add_tests(TARGET lab_04_tests)
endif()
