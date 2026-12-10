#include <stdio.h>
#include <assert.h>

int high_bit(int n);
int low_bit(int n);

int main() {
    int n;
    int res = scanf("%d", &n);
    assert(res == 1);
    int hb = high_bit(n);
    int lb = low_bit(n);

    if (hb == -1 && lb == -1) printf("NO");
    else printf("%d %d", hb, lb);

    return 0;
}

int high_bit(int n) {
    if (n == 0) return -1;
    int i = 0;
    while (n > 1) {
        i++;
        n = n >> 1;
    }
    return i;
}

int low_bit(int n) {
    if (n == 0) return -1;
    int i = 0;
    while (!(n & 1)) {
        i++;
        n = n >> 1;
    }
    return i;
}