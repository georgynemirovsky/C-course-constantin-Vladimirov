#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void print_arr(int * arr, int len) {
    int max_nonzero = 0;
    for (int i = len - 1; i >= 0; --i) {
        if (arr[i] != 0) {
            max_nonzero = i;
            break;
        }
    }
    for (int i = 0; i <= max_nonzero; ++i) {
        printf("%d ", arr[i]);
    }

    printf("\n");
}

void karatsuba(int* A, int* B, int* prod, int len) {

    if (len == 2) {
        for (int i = 0; i < len; ++i)
            for (int j = 0; j < len; ++j)
                prod[i + j] += A[i] * B[j];
    } else {
        int sub_len = len / 2;
        int left[sub_len] = {}, right[sub_len] = {}, tmp[len] = {};

        for (int i = 0; i < sub_len; ++i) {
            left[i] = A[i] + A[i + sub_len];
            right[i] = B[i] + B[i + sub_len];
        }

        karatsuba(left, right, tmp, sub_len);
        karatsuba(A, B, prod, sub_len);
        karatsuba(A + sub_len, B + sub_len, prod + len, sub_len);
        
        for (int i = 0; i < len; ++i) {
            tmp[i] = tmp[i] - prod[i + len] - prod[i];
        }

        for (int i = 0; i < len; ++i) {
            prod[i + sub_len] += tmp[i];
        }
    }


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

    int prod[a + b] = {};
    karatsuba(A_poly, B_poly, prod, a);

    print_arr(prod, a + b);

    free(A_poly);
    free(B_poly);
}