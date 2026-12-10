#include <stdio.h>
#include <assert.h>

long long lm(long long n);

long long gcd(long long a, long long b) {
    while (b > 0) {
        int rest = a % b;
        a = b;
        b = rest;
    }
    return a;
}

long long lcm(long long a, long long b) {
    return a * b / gcd(a, b);
}

int main() {
    int n = 0;
    int res = scanf("%d", &n);
    assert(res == 1);
    long long ans = lm(n);
    printf("%lld", ans);
    return 0;
}

long long lm(long long n) {
    long long res = 2;
    for (int i = 2; i <= n; ++i) {
        res = lcm(res, i);
    }
    return res;
}
