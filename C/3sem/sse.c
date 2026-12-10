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

int min_index(int* arr, int start, int end) {
    int min_ind = start;
    for (int i = start + 1; i < end; ++i)
        if (arr[min_ind] > arr[i]) min_ind = i;
    return min_ind;
}

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void selection_sort(int * arr, int len, int last) {
    for (int i = last; i < len; ++i) {
        int min_idx = min_index(arr, i, len);
        swap(arr + min_idx, arr + i);
    }
}

int main() {
    unsigned len, last;
    int res = scanf("%u", &len);
    assert(res == 1);
    assert(len != 0);
    int* arr = malloc(len * sizeof(int));

    for (int i = 0; i < len; ++i) {
        scanf("%d", arr + i);
    }

    scanf("%d", &last);

    selection_sort(arr, len, last);

    print_arr(arr, len);

    free(arr);
    return 0;
}