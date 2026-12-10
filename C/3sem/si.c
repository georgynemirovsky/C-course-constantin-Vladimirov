#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

void print_arr(const int* arr, unsigned len) {
    if (len == 0) {
        printf("%d", 0);
        return;
    }
    for (unsigned i = 0; i < len; ++i) {
        printf("%d ", arr[i]);
    }
}

int moveright(int *arr, int key, int last) {
    int pos = 0;
    while (key >= arr[pos] && pos < last) {
        pos++;
    }
    for (int i = last; i > pos; --i) {
        arr[i] = arr[i - 1];
    }
    return pos;
}

void inssort(int *arr, int len) {
    int i;
    for (i = 0; i < len; ++i) {
        int key, pos;
        key = arr[i];
        pos = moveright(arr, key, i);
        arr[pos] = key;
    }
}

int main() {
    unsigned len;
    int res = scanf("%u", &len);
    assert(res == 1);

    int* arr = malloc(len * sizeof(int));

    for (int i = 0; i < len; ++i) {
        scanf("%d", arr + i);
    }

    inssort(arr, len);
    print_arr(arr, len);

    free(arr);
    return 0;
}