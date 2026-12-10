#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>

struct sieve_t {
    int n;
    char *s;
};

void fill_sieve(struct sieve_t *sv);

int circular_prime(struct sieve_t *sv, int n);

int nearest_cp(struct sieve_t sv, int n);

void print_sieve(struct sieve_t sv) {
    for (int i = 0; i < sv.n; i++) {
        printf("%d: %d, ", i, sv.s[i]);
    }
    printf("\n");
}

void clean_sieve(struct sieve_t* sv) {
    free(sv->s);
    sv->s = 0;
    sv->n = 0;
}

int main() {
    int n = 0;
    int res = scanf("%d", &n);
    assert(res == 1);

    struct sieve_t sv;
    sv.n = 1000000;
    sv.s = calloc(1000000, sizeof(char));

    fill_sieve(&sv);

    int ans = nearest_cp(sv, n);
    printf("%d", ans);
    clean_sieve(&sv);
    return 0;
}

void fill_sieve(struct sieve_t *sv) {
    sv->s[0] = 1;
    sv->s[1] = 1;

    for (int i = 2; i*i < sv->n; ++i) {
        if (sv->s[i] == 1) continue;
        for (int j = i * i; j < sv->n; j += i) {
            sv->s[j] = 1;
        }
    }
}

int circular_prime(struct sieve_t* sv, int n){
    int digits = 0;
    int n_tmp = n;
    while (n_tmp > 0) {
        digits++;
        n_tmp /= 10;
    }

    for (int i = 0; i < digits; ++i) {
        int tmp = n % 10;
        n /= 10;
        n = pow(10, digits - 1) * tmp + n;
        if (sv->s[n] != 0) return 0;
    }
    return 1;
}

int nearest_cp(struct sieve_t sv, int n) {
    if (n >= 999331) return 999331;
    if (n <= 2) return 2;
    int i = 0;
    while (n - i >= 2 && n + i <= 999331) {
        if (circular_prime(&sv, n - i)) return n - i;
        if (circular_prime(&sv, n + i)) return n + i;
        i++;
    }
}