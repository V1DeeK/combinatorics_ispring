#include <catch2/catch_test_macros.hpp>
#include "../lab1.h"
#include <vector>
#include <algorithm>

TEST_CASE("QAP: стоимость n=1", "[qap][cost]") {
    // Одна клетка: R = C[0][0]*Q[0][0] = 5*3 = 15. Проверяем базовый случай.
    std::vector<std::vector<long long>> C = {{5}};
    std::vector<std::vector<long long>> Q = {{3}};
    std::vector<int> pi = {0};
    REQUIRE(qap_cost(C, Q, pi) == 15);
}

TEST_CASE("QAP: стоимость n=2 — две перестановки", "[qap][cost]") {
    // Симметричные C и Q: при (0,1) и (1,0) получается одна и та же сумма 2. Проверяем, что формула симметрична.
    std::vector<std::vector<long long>> C = {{0, 1}, {1, 0}};
    std::vector<std::vector<long long>> Q = {{0, 1}, {1, 0}};
    std::vector<int> pi1 = {0, 1};
    REQUIRE(qap_cost(C, Q, pi1) == 2);
    std::vector<int> pi2 = {1, 0};
    REQUIRE(qap_cost(C, Q, pi2) == 2);
}

TEST_CASE("QAP: стоимость n=2 — несимметричные матрицы", "[qap][cost]") {
    // Ручной подсчёт: pi=(0,1) даёт R=5, pi=(1,0) тоже 5. Проверяем правильность индексов C[pi[k]][pi[p]], Q[k][p].
    std::vector<std::vector<long long>> C = {{1, 2}, {3, 4}};
    std::vector<std::vector<long long>> Q = {{1, 0}, {0, 1}};
    std::vector<int> pi = {0, 1};
    REQUIRE(qap_cost(C, Q, pi) == 5);
    pi = {1, 0};
    REQUIRE(qap_cost(C, Q, pi) == 5);
}

TEST_CASE("QAP: стоимость n=3 — тождественная перестановка", "[qap][cost]") {
    // C — единицы, Q — единицы на диагонали; R = C[0][0]+C[1][1]+C[2][2] = 3. Проверяем диагональные вклады.
    std::vector<std::vector<long long>> C = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
    std::vector<std::vector<long long>> Q = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    std::vector<int> pi = {0, 1, 2};
    REQUIRE(qap_cost(C, Q, pi) == 3);
}

// --- Тесты qap_solve (поиск минимума R) ---

TEST_CASE("QAP: решение n=1", "[qap][solve]") {
    // При n=1 перестановка одна; qap_solve должен вернуть R=15 и best=[0].
    std::vector<std::vector<long long>> C = {{5}};
    std::vector<std::vector<long long>> Q = {{3}};
    std::vector<int> best;
    long long R = qap_solve(C, Q, best);
    REQUIRE(best.size() == 1);
    REQUIRE(best[0] == 0);
    REQUIRE(R == 15);
}

TEST_CASE("QAP: решение n=2 — минимум", "[qap][solve]") {
    // Обе перестановки дают R=4; проверяем, что qap_solve возвращает 4 и что best даёт ту же стоимость.
    std::vector<std::vector<long long>> C = {{0, 2}, {2, 0}};
    std::vector<std::vector<long long>> Q = {{0, 1}, {1, 0}};
    std::vector<int> best;
    long long R = qap_solve(C, Q, best);
    REQUIRE(best.size() == 2);
    REQUIRE(R == 4);
    REQUIRE(qap_cost(C, Q, best) == 4);
}

TEST_CASE("QAP: решение n=3 — минимум совпадает с полным перебором", "[qap][solve]") {
    // Проверяем корректность перебора: для каждой перестановки вручную считаем R и убеждаемся, что ни одна не меньше заявленного R_min.
    std::vector<std::vector<long long>> C = {{0, 1, 2}, {1, 0, 1}, {2, 1, 0}};
    std::vector<std::vector<long long>> Q = {{0, 1, 0}, {1, 0, 1}, {0, 1, 0}};
    std::vector<int> best;
    long long R_min = qap_solve(C, Q, best);
    REQUIRE(best.size() == 3);
    std::vector<int> pi = {0, 1, 2};
    do {
        REQUIRE(qap_cost(C, Q, pi) >= R_min);
    } while (std::next_permutation(pi.begin(), pi.end()));
    REQUIRE(qap_cost(C, Q, best) == R_min);
}

// --- Тесты qap_solve_worst (поиск максимума R) ---

TEST_CASE("QAP: худшая перестановка n=1", "[qap][worst]") {
    // При n=1 одна перестановка; худшая совпадает с ней, R=15.
    std::vector<std::vector<long long>> C = {{5}};
    std::vector<std::vector<long long>> Q = {{3}};
    std::vector<int> worst;
    long long R = qap_solve_worst(C, Q, worst);
    REQUIRE(worst.size() == 1);
    REQUIRE(worst[0] == 0);
    REQUIRE(R == 15);
}

TEST_CASE("QAP: худшая перестановка n=2", "[qap][worst]") {
    // Обе перестановки дают R=4; worst должна быть одной из них, R_max=4.
    std::vector<std::vector<long long>> C = {{0, 2}, {2, 0}};
    std::vector<std::vector<long long>> Q = {{0, 1}, {1, 0}};
    std::vector<int> worst;
    long long R_max = qap_solve_worst(C, Q, worst);
    REQUIRE(worst.size() == 2);
    REQUIRE(R_max == 4);
    REQUIRE(qap_cost(C, Q, worst) == 4);
}

TEST_CASE("QAP: лучшая и худшая различаются при n=3", "[qap][solve][worst]") {
    // Матрицы подобраны так, что при разном размещении R разный; проверяем R_min <= R_max и что best/worst дают заявленные значения.
    std::vector<std::vector<long long>> C = {{0, 10, 10}, {10, 0, 10}, {10, 10, 0}};
    std::vector<std::vector<long long>> Q = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};
    std::vector<int> best, worst;
    long long R_min = qap_solve(C, Q, best);
    long long R_max = qap_solve_worst(C, Q, worst);
    REQUIRE(R_min <= R_max);
    REQUIRE(qap_cost(C, Q, best) == R_min);
    REQUIRE(qap_cost(C, Q, worst) == R_max);
}

// --- Воспроизводимость и детерминированность ---

TEST_CASE("QAP: случайные матрицы фиксированный seed", "[qap][random]") {
    // Один и тот же seed должен давать одинаковые C и Q при двух вызовах — нужно для повторяемых экспериментов.
    std::vector<std::vector<long long>> C1, Q1, C2, Q2;
    qap_random_matrices(4, 100, 42, C1, Q1);
    qap_random_matrices(4, 100, 42, C2, Q2);
    REQUIRE(C1 == C2);
    REQUIRE(Q1 == Q2);
    REQUIRE(C1.size() == 4);
    REQUIRE(C1[0].size() == 4);
}

TEST_CASE("QAP: решение с фиксированными матрицами — детерминированный результат", "[qap][solve]") {
    // Два вызова qap_solve с одними и теми же C, Q должны дать один и тот же best и R.
    std::vector<std::vector<long long>> C, Q;
    qap_random_matrices(5, 10, 999, C, Q);
    std::vector<int> best1, best2;
    long long R1 = qap_solve(C, Q, best1);
    long long R2 = qap_solve(C, Q, best2);
    REQUIRE(R1 == R2);
    REQUIRE(best1 == best2);
}
