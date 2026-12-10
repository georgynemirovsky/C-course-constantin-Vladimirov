#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

struct sieve_t {
  int n;
  unsigned char *mod1;
  unsigned char *mod5;
};
int is_prime(struct sieve_t *sv, unsigned n);
void set_prime(struct sieve_t *sv, unsigned n);

void fill_sieve(struct sieve_t *sv) {
    sv->mod1[0] = 1u;
    for (int i = 0; 36 * i * i <= sv->n * 48; ++i) {
        int step_1 = 6 * i + 1;
        int step_5 = 6 * i + 5;

        if (is_prime(sv, step_1)) {
            for (int j = step_1 * step_1; j <= sv->n * 48; j += step_1) {
                set_prime(sv, j);
            }
        }
        if (is_prime(sv, step_5)) {
            for (int j = step_5 * step_5; j <= sv->n * 48; j += step_5) {
                set_prime(sv, j);
            }
        }
    }
}

int is_prime(struct sieve_t *sv, unsigned n) {
    unsigned val_byte = 0;
    unsigned k = n / 6;
    unsigned num_bit = k % 8;
    if (n == 2 || n == 3) return 1;
    if (n % 6 != 1 && n % 6 != 5) return 0;
    if (n % 6 == 1) {
        val_byte = sv->mod1[k / 8];
    } else {
        val_byte = sv->mod5[k / 8];
    }
    return !((val_byte >> num_bit) & 1u);
}

void set_prime(struct sieve_t *sv, unsigned n) {
    int k = n / 6;
    int num_bit = k % 8;
    if (n % 6 != 1 && n % 6 != 5) return;
    if (n % 6 == 1) {
        sv->mod1[k / 8] |= (1u << num_bit);
    } else {
        sv->mod5[k / 8] |= (1u << num_bit);
    }
}

int main() {
    unsigned n = 0;
    scanf("%u", &n);

    struct sieve_t sv;
    sv.n = n;
    sv.mod1 = calloc(n, sizeof(char));
    sv.mod5 = calloc(n, sizeof(char));
    fill_sieve(&sv);

    for (int i = 0; i < n; i++) {
        printf("%x %x\n", sv.mod1[i], sv.mod5[i]);
    }
    // int counter = 0;
    // unsigned i = 0;
    // while (counter < 10) {
    //     if (!is_prime(&sv, i)) {
    //         counter++;
    //         printf("%d ", i);
    //     }
    //     i++;
    // }
    return 0;

}
