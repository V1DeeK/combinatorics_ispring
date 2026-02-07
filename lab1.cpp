#include "lab1.h"

long long factorial(int n) {
    if (n < 0) return 0;
    long long result = 1;
    for (int i = 2; i <= n; ++i)
        result *= i;
    return result;
}
