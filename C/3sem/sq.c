#include <stdio.h>
#include <stdlib.h>

void swap(int * a, int * b);
unsigned partition(int *arr, unsigned low, unsigned high);
void qsort_impl(int *arr, unsigned low, unsigned high);
void qsortt(int *arr, unsigned len) { qsort_impl(arr, 0u, len - 1); }

void qsort_impl(int *arr, unsigned low, unsigned high) {
  if (low >= high) return;
  unsigned pi = partition(arr, low, high);
  if (pi > low) qsort_impl(arr, low, pi - 1);
  if (pi < high) qsort_impl(arr, pi + 1, high);
}

void swap(int * a, int * b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

unsigned partition(int *arr, unsigned low, unsigned high) {

    int key = arr[low];
    int lhs = low + 1, rhs = high;
    while (lhs < rhs) {

        if (arr[lhs] <= key) {
            lhs++;
            continue;
        }
        if (arr[rhs] > key) {
            rhs--;
            continue;
        }

        swap(arr + lhs, arr + rhs);
        lhs++;
        rhs--;
    }
    if (arr[lhs] <= key) {
        swap(arr + lhs, arr + low);
        return lhs;
    }

    swap(arr + lhs - 1, arr + low);

    return lhs - 1;
}

int main() {
    unsigned n = 0;
    scanf("%u", &n);

    int arr[n];

    for (int i = 0; i < n; ++i) {
        scanf("%d", arr + i);
    }

    qsortt(arr, n);

    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
    return 0;
}