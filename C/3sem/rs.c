#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>

void print_arr(int * arr, int len) {
    for (int i = 0; i < len; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bitwise_sort(int * arr, int len, int category) {
    int bucket[10] = {};

    int exp = pow(10, category);
    for (int i = 0; i < len; ++i) {
        bucket[arr[i] / exp % 10]++;
    }

    int t1 = bucket[0], t2 = bucket[1];
    bucket[0] = 0;
    for (int i = 1; i < 10; ++i) {
        t2 = bucket[i];
        bucket[i] = bucket[i - 1] + t1;
        t1 = t2;
    }

    int tmp[len];
    for (int i = 0; i < len; ++i) {
        tmp[bucket[arr[i] / exp % 10]] = arr[i];
        bucket[arr[i] / exp % 10]++;
    }

    for (int i = 0; i < len; ++i) {
        arr[i] = tmp[i];
    }
}
int main () {
    int len, category;
    scanf("%d", &len);
    int arr[len];

    for (int i = 0; i < len; ++i) {
        scanf("%d", arr + i);
    }

    scanf("%d", &category);

    bitwise_sort(arr, len, category);
    print_arr(arr, len);
    return 0;
}