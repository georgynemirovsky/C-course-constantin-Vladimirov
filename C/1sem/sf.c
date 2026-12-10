#include <stdio.h>
#include <assert.h>

void fib_ns(int n);
int main(int argc, char* argv) {
    unsigned x;
    scanf("%d", &x);

    fib_ns(x);
    return 0;
}

void fib_ns(int n){
    int prev = 1;
    int last = 1;

    int last_fib = 1;
    while (last + prev <= n){
        int tmp = last;
        last += prev;
        prev = tmp;
        last_fib++;
    }

    int flag_NAF = 0;
    for (int i = last_fib; i > 0; --i){
        if (n - last >= 0 && flag_NAF == 0){
            n -= last;
            printf("%d", 1);
            flag_NAF = 1;
        } else {
            printf("%d", 0);
            flag_NAF = 0;
        }
        prev = last - prev;
        last = last - prev;
    }
}