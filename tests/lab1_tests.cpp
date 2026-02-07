// Автотесты для лабы 1 (Combinatorics)
// Запуск: в CLion — правый клик по lab_1_tests → Run, или через меню Run → Run 'lab_1_tests'
// Из терминала: cd cmake-build-debug && ctest

#include <catch2/catch_test_macros.hpp>
#include "../lab1.h"

TEST_CASE("Factorial 0 and 1", "[factorial]") {
    REQUIRE(factorial(0) == 1);
    REQUIRE(factorial(1) == 1);
}

TEST_CASE("Factorial small numbers", "[factorial]") {
    REQUIRE(factorial(2) == 2);
    REQUIRE(factorial(3) == 6);
    REQUIRE(factorial(4) == 24);
    REQUIRE(factorial(5) == 120);
}

TEST_CASE("Factorial negative", "[factorial]") {
    REQUIRE(factorial(-1) == 0);
}
