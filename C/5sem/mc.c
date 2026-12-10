#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
int min(int a, int b) {
    return (a < b) ? a : b;
}


int min_coins(int sum, int* weights, int len, int* V) {
    if (sum == 0) return 0;
    if (sum < 0) return INT_MAX;
    if (V[sum] != INT_MAX) return V[sum];

    for (int i = 0; i < len; ++i) {
        int ct = min_coins(sum - weights[i], weights, len, V);
        if (ct == INT_MAX) continue;
        V[sum] = min(V[sum], ct + 1);
    }
    return V[sum];
}

int main() {
    int sum, w;
    scanf("%d %d", &sum, &w);

    int weights[w], V[sum + 1];
    for (int i = 0; i <= sum; ++i) {
        V[i] = INT_MAX;
    }
    for (int i = 0; i < w; ++i) {
        scanf("%d", weights + i);
    }

    printf("%d", min_coins(sum, weights, w, V));
    return 0;
}