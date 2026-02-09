#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include "lab1.h"

// Факториал n как double для оценки времени перебора (n! перестановок).
static double factorial_d(int n) {
    if (n <= 1) return 1.0;
    double r = 1.0;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

// граф в формате DOT: вершины — предприятия, рёбра — потоки Q
static std::string build_dot_flow_graph(const std::vector<std::vector<long long>>& Q) {
    std::ostringstream out;
    const int n = static_cast<int>(Q.size());
    out << "graph G {\n  label=\"Потоки между предприятиями (матрица Q), n=" << n << "\";\n  labelloc=t;\n";
    for (int k = 0; k < n; ++k)
        for (int p = k + 1; p < n; ++p)
            if (Q[k][p] != 0 || Q[p][k] != 0)
                out << "  " << k << " -- " << p << " [label=\"" << (Q[k][p] + Q[p][k]) << "\"];\n";
    out << "}\n";
    return out.str();
}

// Строит граф в формате DOT: вершины — места, рёбра — расстояния/затраты C.
static std::string build_dot_distance_graph(const std::vector<std::vector<long long>>& C) {
    std::ostringstream out;
    const int n = static_cast<int>(C.size());
    out << "graph G {\n  label=\"Расстояния между местами (матрица C), n=" << n << "\";\n  labelloc=t;\n";
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (C[i][j] != 0 || C[j][i] != 0)
                out << "  " << i << " -- " << j << " [label=\"" << (C[i][j] + C[j][i]) << "\"];\n";
    out << "}\n";
    return out.str();
}

// Строит двудольный граф назначения: слева предприятия, справа места, рёбра — оптимальное размещение.
static std::string build_dot_assignment_graph(const std::vector<int>& best_perm, int n) {
    std::ostringstream out;
    out << "digraph G {\n  label=\"Оптимальное назначение: предприятие -> место\";\n  labelloc=t;\n";
    out << "  rankdir=LR;\n  node [shape=box];\n";
    for (int k = 0; k < n; ++k)
        out << "  P" << k << " [label=\"Предпр. " << k << "\"];\n";
    for (int i = 0; i < n; ++i)
        out << "  M" << i << " [label=\"Место " << i << "\"];\n";
    for (int k = 0; k < n; ++k)
        out << "  P" << k << " -> M" << best_perm[k] << " [label=\"назначено\"];\n";
    out << "}\n";
    return out.str();
}

// Печать перестановки в виде [ a, b, c, ... ] в консоль.
static void print_permutation(const std::vector<int>& pi) {
    std::cout << "[ ";
    for (size_t i = 0; i < pi.size(); ++i)
        std::cout << pi[i] << (i + 1 < pi.size() ? ", " : " ");
    std::cout << "]";
}

// Вывод оценки времени для заданных n (n_ref и time_ref_sec — опорные, остальные — по формуле).
static void print_estimates(double time_ref_sec, int n_ref,
                           double age_earth_years, double age_universe_years,
                           double seconds_per_year) {
    double fact_ref = factorial_d(n_ref);
    std::cout << std::fixed << std::setprecision(6);
    for (int n : {20, 50, 100}) {
        double fact_n = factorial_d(n);
        double estimate_sec = time_ref_sec * (fact_n / fact_ref);
        double estimate_years = estimate_sec / seconds_per_year;
        std::cout << "  n = " << std::setw(3) << n
                  << "  будет примерно: " << std::scientific << estimate_sec << " с ("
                  << std::fixed << estimate_years << " лет)";
        if (estimate_years >= 1.0) {
            if (estimate_years >= age_earth_years)
                std::cout << "  — в " << (estimate_years / age_earth_years) << " раз больше возраста Земли";
            else
                std::cout << "  — в " << (age_earth_years / estimate_years) << " раз меньше возраста Земли";
            if (estimate_years >= age_universe_years)
                std::cout << ", в " << (estimate_years / age_universe_years) << " раз больше возраста Вселенной";
            else
                std::cout << ", в " << (age_universe_years / estimate_years) << " раз меньше возраста Вселенной";
        }
        std::cout << "\n";
    }
    std::cout << std::fixed;
}

int main() {
    const unsigned seed = 12345u;
    const double age_earth_years = 4.54e9;
    const double age_universe_years = 13.8e9;
    const double seconds_per_year = 365.25 * 24 * 3600;

    std::cout << "Квадратичная задача о назначениях\n\n";
    std::cout << "Введите n (число предприятий и мест, 1 и больше): ";

    int n = 0;
    if (!(std::cin >> n) || n < 1) {
        std::cout << "Ошибка: нужно целое число n >= 1.\n";
        return 1;
    }

    if (n <= 10) {
        std::vector<std::vector<long long>> C, Q;
        qap_random_matrices(n, 10, seed, C, Q);

        std::cout << "\n--- Результат для n = " << n << " ---\n";
        auto t_start = std::chrono::steady_clock::now();

        std::vector<int> best_perm, worst_perm;
        long long R_min = qap_solve(C, Q, best_perm);
        long long R_max = qap_solve_worst(C, Q, worst_perm);

        auto t_end = std::chrono::steady_clock::now();
        double time_sec = std::chrono::duration<double>(t_end - t_start).count();

        std::cout << "  Время работы: " << std::fixed << std::setprecision(6) << time_sec << " с\n";
        std::cout << "  Оптимальная перестановка (R min): "; print_permutation(best_perm); std::cout << "  R = " << R_min << "\n";
        std::cout << "  Худшая перестановка (R max):     "; print_permutation(worst_perm); std::cout << "  R = " << R_max << "\n";

        std::cout << "\n--- Графы для визуализации (скопируйте в онлайн-редактор) ---\n\n";
        std::cout << "Откройте в браузере: https://dreampuf.github.io/GraphvizOnline/\n";
        std::cout << "или: https://graphonline.ru/ (режим «Граф по матрице» или вставка рёбер).\n\n";
        std::cout << "1) Граф потоков между предприятиями (матрица Q):\n";
        std::cout << "----------------------------------------\n" << build_dot_flow_graph(Q) << "----------------------------------------\n\n";
        std::cout << "2) Граф расстояний между местами (матрица C):\n";
        std::cout << "----------------------------------------\n" << build_dot_distance_graph(C) << "----------------------------------------\n\n";
        std::cout << "3) Оптимальное назначение (предприятие -> место):\n";
        std::cout << "----------------------------------------\n" << build_dot_assignment_graph(best_perm, n) << "----------------------------------------\n";
    } else {
        std::cout << "\nДля n > 10 полный перебор не выполняем (слишком долго).\n";
        std::cout << "Для n > 10, а именно n = 20, n = 50, n = 100 — будет примерно столько:\n\n";
        std::vector<std::vector<long long>> C_ref, Q_ref;
        qap_random_matrices(10, 10, seed, C_ref, Q_ref);
        std::vector<int> best_ref;
        auto t_start = std::chrono::steady_clock::now();
        (void) qap_solve(C_ref, Q_ref, best_ref);
        auto t_end = std::chrono::steady_clock::now();
        double time_10_sec = std::chrono::duration<double>(t_end - t_start).count();
        print_estimates(time_10_sec, 10, age_earth_years, age_universe_years, seconds_per_year);
    }
    return 0;
}
