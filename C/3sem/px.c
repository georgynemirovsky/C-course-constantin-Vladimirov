#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void mult_mod(unsigned **a, unsigned **b, unsigned mod) {
    unsigned **prod = malloc(N * sizeof(unsigned*));
    
    for (unsigned i = 0; i < N; ++i) {
        prod[i] = calloc(N, sizeof(unsigned));
    }

    for (unsigned i = 0; i < N; ++i) {
        for (unsigned j = 0; j < N; ++j) {
            for (unsigned k = 0; k < N; ++k) {
                prod[i][j] = (prod[i][j] + a[i][k] * b[k][j]) % mod ;
            } 
        }
    }

    for (unsigned i = 0; i < N; ++i) {
        for (unsigned j = 0; j < N; ++j) {
            a[i][j] = prod[i][j];
        }
        free(prod[i]);
    }
    free(prod);
}
void powNxN (unsigned (*A)[N], unsigned k, unsigned m) {
    unsigned **prod = malloc(N * sizeof(unsigned*));
    unsigned **mult = malloc(N * sizeof(unsigned*));

    for (unsigned i = 0; i < N; ++i) {
        prod[i] = calloc(N, sizeof(unsigned));
        prod[i][i]++;
        mult[i] = calloc(N, sizeof(unsigned));
        for (unsigned j = 0; j < N; ++j) {
            mult[i][j] = A[i][j] % m;
        }
    }

    while (k > 0) {
        if (k % 2 == 1) {
            mult_mod(prod, mult, m);
            k--;
        }
        k /= 2;
        mult_mod(mult, mult, m);
    }

    for (unsigned i = 0; i < N; ++i) {
        for (unsigned j = 0; j < N; ++j) {
            A[i][j] = prod[i][j];
        }
        free(prod[i]);
        free(mult[i]);
    }
    free(prod);
    free(mult);
}