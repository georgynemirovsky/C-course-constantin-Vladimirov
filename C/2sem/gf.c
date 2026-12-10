#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>

struct sieve_t {
    int n;
    char *s;
};

void max_gf(struct sieve_t sv, int n);
void fill_sieve(struct sieve_t *sv);
// int nth_prime(struct sieve_t *sv, int N);

void print_sieve(struct sieve_t sv) {
    for (int i = 0; i < sv.n; i++) {
        printf("%d: %d, ", i, sv.s[i]);
    }
    printf("\n");
}

int max_end_sequence(int n) {
    return 2 * (n - 1) * (n - 1) + (n - 1);
}

void clean_sieve(struct sieve_t* sv) {
    free(sv->s);
    sv->s = 0;
    sv->n = 0;
}

int main(int argc, char* argv[]) {
    struct sieve_t sv;
    int n;
    scanf("%d", &n);
    int max_end = max_end_sequence(n);
    sv.n = max_end;
    sv.s = calloc(max_end, sizeof(char));
    if (sv.s == NULL) {
        printf("Can't use memory");
        abort();
    }

    fill_sieve(&sv);
    max_gf(sv, n);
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

void max_gf(struct sieve_t sv, int n) {
    int res_len = 1;
    int res_a = 0;
    int res_b = 0;
    for (int a = -n; a < n; ++a) {
        for (int b = 0; b < n; ++b) {
            if (sv.s[b] == 0) {
                int i = 1;
                while (i * i + a * i + b > 0 && sv.s[i * i + a * i + b] == 0) {
                    i++;
                }
                if (res_len < i) {
                    res_len = i;
                    res_a = a;
                    res_b = b;
                }
            }
        }
    }
    printf("%d %d %d", res_a, res_b, res_len);
}

#if 0
int nth_prime(struct sieve_t *sv, int N) {
    int res = 0;
    int counter = 0;
    int iter = 0;
    while (counter < N && iter < sv->n) {
        if (sv->s[iter] == 0) { counter++; res = iter; }
        iter++;
    }

    return res;
}
#endif