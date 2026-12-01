cmake_minimum_required(VERSION 3.20)
project(lab_06_library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

option(ENABLE_SANITIZERS "Enable AddressSanitizer" OFF)
if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT MSVC)
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    else()
        message(FATAL_ERROR "ENABLE_SANITIZERS requires GCC or Clang")
    endif()
endif()

add_library(library_lib
    src/criteria.cpp
    src/commands.cpp
    src/queries.cpp
    src/factories.cpp
    src/menu.cpp
)
target_include_directories(library_lib PUBLIC include)

add_executable(lab_06_main src/main.cpp)
target_link_libraries(lab_06_main PRIVATE library_lib)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()
    add_executable(lab_06_tests tests/library_test.cpp)
    target_link_libraries(lab_06_tests PRIVATE library_lib GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(lab_06_tests DISCOVERY_MODE PRE_TEST)
endif()
