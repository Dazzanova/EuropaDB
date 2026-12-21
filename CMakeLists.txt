cmake_minimum_required(VERSION 3.16)

project(EuropaDB VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

# Core database library
add_library(europadb_core
    src/types/value.cpp
    src/types/column.cpp
    src/types/row.cpp
    src/types/schema.cpp
    src/types/table.cpp
)

target_include_directories(europadb_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Database executable
add_executable(europadb
    src/main.cpp
)

target_link_libraries(europadb PRIVATE
    europadb_core
)

# Testing
if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(europadb_tests
        tests/unit/types/value_test.cpp
        tests/unit/types/column_test.cpp
        tests/unit/types/row_test.cpp
        tests/unit/types/schema_test.cpp
        tests/unit/types/table_test.cpp
    )

    target_link_libraries(europadb_tests PRIVATE
        europadb_core
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(europadb_tests)
endif()
