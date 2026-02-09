#pragma once
#include <vector>

long long qap_cost(const std::vector<std::vector<long long>> &C,
                   const std::vector<std::vector<long long>> &Q,
                   const std::vector<int>& pi);

long long qap_solve(const std::vector<std::vector<long long>>& C,
                   const std::vector<std::vector<long long>>& Q,
                   std::vector<int>& best_permutation);

long long qap_solve_worst(const std::vector<std::vector<long long>>& C,
                          const std::vector<std::vector<long long>>& Q,
                          std::vector<int>& worst_permutation);

void qap_random_matrices(int n, int max_val, unsigned seed,
                         std::vector<std::vector<long long>>& C,
                         std::vector<std::vector<long long>>& Q);

double qap_measure_time(int n, unsigned seed);