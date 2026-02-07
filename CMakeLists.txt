cmake_minimum_required(VERSION 3.16)
project(lab_1)

set(CMAKE_CXX_STANDARD 23)

# ---- Основная программа ----
add_executable(lab_1 main.cpp lab1.cpp)

# ---- Автотесты (Catch2 скачивается при первой настройке CMake) ----
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.6.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(lab_1_tests tests/lab1_tests.cpp lab1.cpp)
target_link_libraries(lab_1_tests PRIVATE Catch2::Catch2WithMain)

enable_testing()
add_test(NAME lab_1_tests COMMAND lab_1_tests)
