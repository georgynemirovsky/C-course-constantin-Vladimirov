#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

struct sieve_t {
  int n;
  unsigned char *s;
};
int is_prime(struct sieve_t *sv, unsigned n);

void fill_sieve(struct sieve_t *sv) {
    sv->s[0] = 0 | 1u;
    sv->s[0] = sv->s[0] | (1u << 1);
    for (int i = 2; i*i < sv->n * 8; ++i) {
        if (is_prime(sv, i)) continue;
        for (int j = i * i; j < sv->n * 8; j += i) {
            int num_byte = j / 8;
            int num_bit = j % 8;
            sv->s[num_byte] = sv->s[num_byte] | (1u << num_bit);
        }
    }
}

int is_prime(struct sieve_t *sv, unsigned n) {
    int val_byte = sv->s[n / 8];
    int num_bit = n % 8;
    return (val_byte >> num_bit) & 1u;
}

int main() {
    unsigned n = 0;
    scanf("%u", &n);

    struct sieve_t sv;
    sv.n = n;
    sv.s = calloc(n, sizeof(char));
    fill_sieve(&sv);
    int counter = 0;
    unsigned i = 0;
    while (counter < 10) {
        if (!is_prime(&sv, i)) {
            counter++;
            printf("%d ", i);
        }
        i++;
    }
    return 0;

}
