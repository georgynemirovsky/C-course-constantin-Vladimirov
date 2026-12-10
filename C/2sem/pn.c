#include <stdio.h>
#include <assert.h>

int is_prime(int n) {
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return 0;
    }
    return 1;
}
int pn(int n);

int main(int argc, char* argv[]) {
    int n;
    int res = scanf("%d", &n);
    int prime_n = pn(n);
    printf("%d", prime_n);
    return 0;
}

int pn(int n) {
    int counter = 1;
    while (n > 0) {
        counter++;
        if (is_prime(counter)) n--;
    }
    return counter;
}