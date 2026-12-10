#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void arr_range(const int *arr, unsigned len) {
    if (len == 0) {
        printf("%d %d", 0, 0);
        return;
    }
    int min = arr[0], max = arr[0];
    for (unsigned i = 1; i < len; ++i) {
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }

    printf("%d %d", min, max);
}
int main() {
    unsigned len; 
    int res = scanf("%u", &len);
    assert(res == 1);
    int* arr = malloc(len * sizeof(int));
    for (int i = 0; i < len; ++i) {
        scanf("%d", arr+i);
    }
    arr_range(arr, len);
    free(arr);

    return 0;
}