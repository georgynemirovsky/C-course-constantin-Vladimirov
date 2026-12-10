#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>

unsigned long long pow_mod(unsigned long long a, unsigned long long n, unsigned long long mod) {
    unsigned long long mult = a % mod;
    unsigned long long res = 1;
    while (n > 0) {
        if (n % 2 == 1) {
            n--;
            res = res * mult % mod;
        }
        n /= 2;
        mult = mult * mult % mod; 
    }
    return res;
}

int is_prime(unsigned long long p) {
    srand(time(NULL));
    for (int i = 0; i < 100; ++i) {
        unsigned long long a = (unsigned long long)rand() % p;
        while (a % p == 0) {
            a = (unsigned long long)rand() % p;
        }
        if (pow_mod(a, p - 1, p) != 1) {

            return 0;
        }
    }

    return 1;
}

int main() {
    unsigned long long p;
    scanf("%llu", &p);
    printf("%llu", is_prime(p));
    return 0;
}