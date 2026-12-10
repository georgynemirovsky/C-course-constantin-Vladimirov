#include <stdio.h>
#include <assert.h>

struct Matrix {
    int x00;
    int x01;
    int x10;
    int x11;
};

struct Matrix matrix_mult_mod(struct Matrix a, struct Matrix b, int m);
void fast_matrix_pow_mod(int x00, int x01, int x10, int x11, int n, int m);

int main(int argc, char* argv[]){
    int x00, x01, x10, x11, n, m;
    int res = scanf("%d%d%d%d%d%d", &x00, &x01, &x10, &x11, &n, &m);
    assert(res == 6);
    fast_matrix_pow_mod(x00, x01, x10, x11, n, m);
    return 0;
}

struct Matrix matrix_mult_mod(struct Matrix a, struct Matrix b, int m){
    struct Matrix res = {(a.x00 * b.x00 + a.x01 * b.x10) % m,
                  (a.x00 * b.x01 + a.x01 * b.x11) % m,
                  (a.x10 * b.x00 + a.x11 * b.x10) % m,
                  (a.x10 * b.x01 + a.x11 * b.x11) % m};
    return res;
}

void fast_matrix_pow_mod(int x00, int x01, int x10, int x11, int n, int m){
    struct Matrix prod = {1, 0, 0, 1};
    struct Matrix mult = {x00 % m, x01 % m, x10 % m, x11 % m};

    while (n > 0) {
        if (n % 2 == 1){
            prod = matrix_mult_mod(prod, mult, m);
            n--;
        }
        n /= 2;
        mult = matrix_mult_mod(mult, mult, m);
    }

    printf("%d %d %d %d", prod.x00, prod.x01, prod.x10, prod.x11);
}