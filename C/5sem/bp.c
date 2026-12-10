#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

int max_cost(int sum, int* weights, int len) {
    int V[sum + 1][len + 1] = {};
    for (int i = 0; i <= len; ++i) {
        for (int j = 0; j <= sum; ++j) {
            if (i == 0 || j == 0) {V[j][i] = 0; continue;}
            if (j - weights[i - 1] < 0 || V[j][i - 1] > V[j - weights[i - 1]][i - 1]) V[j][i] = V[j][i - 1];
            else V[j][i] = 1 + V[j - weights[i - 1]][i - 1];
        }
    }

    return V[sum][len];
}

int main() {
    int n, len;

    scanf("%d %d", &n, &len);

    int weights[len];
    for (int i = 0; i < len; ++i) {
        scanf("%d", weights + i);
    }


    printf("%d\n", max_cost(n, weights, len));
    return 0;
}