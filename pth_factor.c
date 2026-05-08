#include <stdio.h>

long pthFactor(long n, long p) {

    long factors[1000000];
    long count = 0;

    for (long i = 1; i * i <= n; i++) {

        if (n % i == 0) {
            factors[count++] = i;
        }
    }

    int perfectSquare =
        (factors[count - 1] * factors[count - 1] == n);

    long total =
        perfectSquare ? (count * 2 - 1) : (count * 2);

    if (p > total)
        return 0;

    if (p <= count)
        return factors[p - 1];

    long idx = p - count;

    if (perfectSquare)
        return n / factors[count - idx - 1];

    return n / factors[count - idx];
}

int main() {

    long n, p;

    scanf("%ld %ld", &n, &p);

    printf("%ld\n", pthFactor(n, p));

    return 0;
}