#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void print_arr(int * arr, int len) {
    for (int i = 0; i < len; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void make_bucket(int * arr, int len) {
    int max = arr[0];
    // print_arr(arr, len);
    for (int i = 1; i < len; ++i) {
        if (arr[i] > max) max = arr[i];
    }
    int* bucket = calloc(max + 1, sizeof(int));

    for (int i = 0; i < len; ++i) {
        bucket[arr[i]]++;
    }
    print_arr(bucket, max + 1);

    free(bucket);
}
int main () {
    int len;
    scanf("%d", &len);
    int arr[len];

    for (int i = 0; i < len; ++i) {
        scanf("%d", arr + i);
    }

    make_bucket(arr, len);
    return 0;
}