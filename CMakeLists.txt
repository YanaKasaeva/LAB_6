cmake_minimum_required(VERSION 3.16)
project(lab06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/src)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.0.zip
)
FetchContent_MakeAvailable(googletest)

# Основная программа
add_executable(main
        src/main.cpp
        src/NPC.cpp
        src/Observer.cpp
        src/Visitor.cpp
        src/Factory.cpp
        src/DungeonEditor.cpp
)

# Тесты
add_executable(tests
        tests/test_google.cpp
        src/NPC.cpp
        src/Observer.cpp
        src/Visitor.cpp
        src/Factory.cpp
        src/DungeonEditor.cpp
)

# Линковка
target_link_libraries(main PRIVATE gtest_main)
target_link_libraries(tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)