#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

unsigned long long mult_mod(unsigned long long a, unsigned long long n, unsigned long long mod) {
    unsigned long long prod = 0;
    unsigned long long summand = a % mod;
    while (n > 0) {
        if (n % 2 == 1) {
            n--;
            prod = (prod + summand) % mod;
        }
        n /= 2;
        summand = (summand + summand) % mod;
    }
    return prod;
}
unsigned long long pow_mod(unsigned long long a, unsigned long long n, unsigned long long mod) {
    unsigned long long mult = a % mod;
    unsigned long long res = 1;
    while (n > 0) {
        // n--;
        // res = (res * mult) % mod;
        if (n % 2 == 1) {
            n--;
            res = mult_mod(res, mult, mod);
        }
        n /= 2;
        mult = mult_mod(mult, mult, mod); 
    }
    return res;
}

int is_prime(unsigned long long p) {
    srand(time(NULL));
    for (int i = 0; i < 100; ++i) {
        unsigned long long a = rand();
        while (a % p == 0) {
            a = rand();
        }
        if (pow_mod(a, p - 1, p) != 1) {
            return 0;
        }
    }

    return 1;
}

int naive_is_prime(unsigned long long p) {
    if (p % 2 == 0) return 0;
    for (int i = 3; i * i <= p; i+=2) 
        if (p % i == 0) return 0;
    return 1;
}

int main() {
    unsigned long long k, n;
    int res = scanf("%llu %llu", &k, &n);
    assert(res == 2);
    unsigned long long prev = 0, now = 1, max_prime = 0;
    while (now < pow(2, 60)) {
        unsigned long long tmp = k * now + n * prev;
        prev = now;
        now = tmp;
        if (now == 1) continue;
        
        if (is_prime(now)) max_prime = now;
        int i = 0;
    }
    printf("%llu", max_prime);
    return 0;
}