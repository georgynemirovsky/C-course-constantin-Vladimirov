#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int majority_element(const int *parr, int len);

int main () {
    int n;
    scanf("%d", &n);
    int arr[n];

    for (int i = 0; i < n; ++i) {
        scanf("%d", arr + i);
    }

    printf("%d", majority_element(arr, n));
    return 0;
}

int majority_element(const int *parr, int len) {
    int max_el = parr[0];
    int idx = 0;
    for (int i = 1; i < len; ++i) {
        if (max_el != parr[i])
            if (idx == 0) max_el = parr[i];
            else idx--;
        else idx++;
    }
    idx = 0;
    for (int i = 0; i < len; ++i) {
        if (parr[i] == max_el) idx++;
        if (idx > len / 2) return max_el;
    }
    return -1;
}