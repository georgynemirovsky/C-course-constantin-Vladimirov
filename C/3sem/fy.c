#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int myrand();
void print_arr(const int* arr, unsigned len) {
    if (len == 0) {
        printf("%d", 0);
        return;
    }
    for (unsigned i = 0; i < len; ++i) {
        printf("%d ", arr[i]);
    }
}

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void shuffle(int* arr, unsigned len) {
    for (int i = len - 1; i > 0; --i) {
        int j = myrand() % (i + 1);
        swap(arr + i, arr + j);
    }

    print_arr(arr, len);
}

int myrand() {
  static unsigned long int seed = 1;
  seed = seed * 1103515245 + 12345;
  return (unsigned int)(seed / 65536) % 32768;
}

int main() {
    unsigned len;
    int res = scanf("%u", &len);
    assert(res == 1);

    int* arr = malloc(len * sizeof(int));

    for (int i = 0; i < len; ++i) {
        scanf("%d", arr + i);
    }

    shuffle(arr, len);

    free(arr);
    return 0;
}
