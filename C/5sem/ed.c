#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int comp(char a, char b, int swap_cost) {
    return (a == b) ? 0 : swap_cost;
}

int min(int a, int b, int c) {
    if (a <= b && b <= c) return a;
    if (b <= a && b <= c) return b;
    return c;
}

int conv_cost(char* from, int from_len, char* to, int to_len, int a, int b, int c) {
    int V[from_len + 1][to_len + 1] = {};
    for (int i = 0; i <= from_len; ++i) {
        for (int j = 0; j <= to_len; ++j) {
            if (i == 0) {V[i][j] = a * j; continue;}
            if (j == 0) {V[i][j] = b * i; continue;}
            V[i][j] = min(V[i - 1][j - 1] + comp(from[i - 1], to[j - 1], c), V[i - 1][j] + b, V[i][j - 1] + a);
        }
    }

    // for (int i = 0; i <= from_len; ++i) {
    //     for (int j = 0; j <= to_len; ++j) {
    //         printf("%d ", V[i][j]);
    //     }
    //     printf("\n");
    // }
    return V[from_len][to_len];
}

int main() {
    int add_c, del_c, swap_c;

    scanf("%d %d %d", &add_c, &del_c, &swap_c);
    getchar();

    int from_len, to_len;
    scanf("%d", &from_len);
    getchar();
    char from[from_len + 1];
    scanf("%s", from);
    getchar();
    scanf("%d", &to_len);
    getchar();
    char to[to_len + 1];
    scanf("%s", to);
    getchar();

    printf("%d", conv_cost(from, from_len, to, to_len, add_c, del_c, swap_c));

    return 0;
}