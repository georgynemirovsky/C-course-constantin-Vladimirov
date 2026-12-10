#include <stdio.h>
#include <stdlib.h>

void swap(int * a, int * b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void merge(int *arr, int l, int m, int r);
void merge_sort_imp(int *arr, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    merge_sort_imp(arr, l, m);
    merge_sort_imp(arr, m + 1, r);
    merge(arr, l, m, r);
}
void merge_sort(int *arr, int n) {
    merge_sort_imp(arr, 0, n - 1);
}

void merge(int *arr, int l, int m, int r) {
    int merge_arr[1 + r - l];
    int i = 0;
    int rhs = m + 1;
    int lhs = l;

    while (lhs <= m && rhs <= r) {
        if (arr[lhs] > arr[rhs]) {
            merge_arr[i] = arr[rhs];
            rhs++;
        } else {
            merge_arr[i] = arr[lhs];
            lhs++;
        }
        i++;
    }
    while (lhs <= m) {
        merge_arr[i] = arr[lhs];
        lhs++;
        i++;
    }
    while (rhs <= r) {
        merge_arr[i] = arr[rhs];
        rhs++;
        i++;
    }

    for (int i = l; i <= r; ++i) {
        arr[i] = merge_arr[i - l];
    }
}

int main() {
    unsigned n = 0;
    scanf("%u", &n);

    int arr[n];

    for (int i = 0; i < n; ++i) {
        scanf("%d", arr + i);
    }

    merge_sort(arr, n);

    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
    return 0;
}