#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void invert_bit(int len, int n, int* arr);

void print_arr(int n, int arr[]) {
    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
}

int main() {
    int len = 0, n = 0;
    int res = scanf("%d", &len);
    assert(res == 1);
    int* arr = malloc(len * sizeof(int));
    int num = 0;
    for (int i = 0; i < len; ++i) {
        scanf("%d", &arr[i]);
    }
    res = scanf("%d", &n);
    assert(res == 1);

    invert_bit(len, n, arr);
    print_arr(len, arr);
    free(arr);
    return 0;
}

void invert_bit(int len, int n, int* arr) {
    if (len * 8 <= n) return;
    int start_byte = n / 8;
    int bit = n % 8;

    arr[start_byte] = arr[start_byte] ^ (1u << bit);
}