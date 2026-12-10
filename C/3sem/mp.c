#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void mult_poly (int* A, int a, int* B, int b) {
    int* prod = calloc(a + b - 1, sizeof(int));

    int max_nonzero = 0;

    for (int i = 0; i < a; ++i) {
        for (int j = 0; j < b; ++j) {
            prod[i + j] += A[i] * B[j];
        }
    }

    for (int i = a + b - 2; i >= 0; --i) {
        if (prod[i] != 0) {
            max_nonzero = i;
            break;
        }
    }
    for (int i = 0; i <= max_nonzero; ++i) {
        printf("%d ",prod[i]);
    }

    free(prod);
}

int main() {
    int a, b;
    scanf("%d %d", &a, &b);

    int* A_poly = malloc(a * sizeof(int));
    int* B_poly = malloc(b * sizeof(int));

    for (int i = 0; i < a; i++) {
        scanf("%d", A_poly + i);
    }
    for (int i = 0; i < b; i++) {
        scanf("%d", B_poly + i);
    }

    mult_poly(A_poly, a, B_poly, b);

    free(A_poly);
    free(B_poly);
}