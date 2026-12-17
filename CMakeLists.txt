cmake_minimum_required(VERSION 3.16)

project(EuropaDB VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_executable(europadb
    src/main.cpp
)

target_include_directories(europadb PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(europadb_tests
        tests/test_main.cpp
    )

    target_link_libraries(europadb_tests PRIVATE
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(europadb_tests)
endif()
