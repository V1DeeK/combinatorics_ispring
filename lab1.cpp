#include "lab1.h"
#include <algorithm>
#include <chrono>
#include <random>

// Вычисление целевой функции R для одной перестановки pi.
long long qap_cost(const std::vector<std::vector<long long>>& C,
                   const std::vector<std::vector<long long>>& Q,
                   const std::vector<int>& pi) {
    const int n = static_cast<int>(pi.size());
    long long R = 0;
    for (int k = 0; k < n; ++k)
        for (int p = 0; p < n; ++p)
            R += C[pi[k]][pi[p]] * Q[k][p];
    return R;
}

// Поиск оптимальной перестановки (минимум R) полным перебором.
long long qap_solve(const std::vector<std::vector<long long>>& C,
                    const std::vector<std::vector<long long>>& Q,
                    std::vector<int>& best_permutation) {
    const int n = static_cast<int>(C.size());
    best_permutation.resize(n);
    for (int i = 0; i < n; ++i)
        best_permutation[i] = i;
    long long best_R = qap_cost(C, Q, best_permutation);
    std::vector<int> pi = best_permutation;
    while (std::next_permutation(pi.begin(), pi.end())) {
        long long R = qap_cost(C, Q, pi);
        if (R < best_R) {
            best_R = R;
            best_permutation = pi;
        }
    }
    return best_R;
}

// Поиск худшей перестановки (максимум R);
long long qap_solve_worst(const std::vector<std::vector<long long>>& C,
                         const std::vector<std::vector<long long>>& Q,
                         std::vector<int>& worst_permutation) {
    const int n = static_cast<int>(C.size());
    worst_permutation.resize(n);
    for (int i = 0; i < n; ++i)
        worst_permutation[i] = i;
    long long worst_R = qap_cost(C, Q, worst_permutation);
    std::vector<int> pi = worst_permutation;
    while (std::next_permutation(pi.begin(), pi.end())) {
        long long R = qap_cost(C, Q, pi);
        if (R > worst_R) {
            worst_R = R;
            worst_permutation = pi;
        }
    }
    return worst_R;
}

// Генерация двух случайных матриц C и Q.
void qap_random_matrices(int n, int max_val, unsigned seed,
                         std::vector<std::vector<long long>>& C,
                         std::vector<std::vector<long long>>& Q) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(1, max_val);
    C.assign(n, std::vector<long long>(n));
    Q.assign(n, std::vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            C[i][j] = dist(gen);
            Q[i][j] = dist(gen);
        }
}

// Замер времени работы решения QAP для заданного n.
double qap_measure_time(int n, unsigned seed) {
    std::vector<std::vector<long long>> C, Q;
    qap_random_matrices(n, 10, seed, C, Q);
    std::vector<int> best;
    auto start = std::chrono::steady_clock::now();
    (void) qap_solve(C, Q, best);//с игнором возвращаемого значения (void)
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> sec = end - start;
    return sec.count();
}
