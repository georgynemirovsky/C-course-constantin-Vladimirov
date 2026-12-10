#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int se(int n);

int main(int argc, char* argv[]) {
    int n;
    int res = scanf("%d", &n);
    int prime_n = se(n);
    printf("%d", prime_n);
    return 0;
}

void cross_composite_num(int divisor, int start, int end, int* arr) {
    for (int i = start; i <= end; i += divisor) {
        if (i % divisor == 0) arr[i]++;
    }
}
int se(int n) {
    int counter = 1;
    int* flag_arr = calloc((n+1), sizeof(int));
    assert(flag_arr != NULL);
    for (int i = 3; i * i <= n; i += 2) {
        cross_composite_num(i, i * i, n, flag_arr);
    }
    for (int i = 3; i <= n; i += 2) {
        if (flag_arr[i] == 0) counter++;
    }
    free(flag_arr);
    return counter;
}