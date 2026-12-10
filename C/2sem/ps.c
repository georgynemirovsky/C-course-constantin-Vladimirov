#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>

struct sieve_t {
    int n;
    char *s;
};

void fill_sieve(struct sieve_t *sv);
int nth_prime(struct sieve_t *sv, int N);

void print_sieve(struct sieve_t sv) {
    for (int i = 0; i < sv.n; i++) {
        printf("%d: %d, ", i, sv.s[i]);
    }
    printf("\n");
}

int max_prime_number(int n) {
    int N = n * (log(n) + log(log(n)));
    return N;
}
int main(int argc, char* argv[]) {
    struct sieve_t sv;
    int number;
    scanf("%d", &number);
    int len = max_prime_number(number);
    sv.n = len;
    sv.s = calloc(len, sizeof(char));
    
    fill_sieve(&sv);

    printf("%d", nth_prime(&sv, number));
    free(sv.s);
    sv.s = 0;
    sv.n = 0;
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