#include <stdio.h>
#include <assert.h>

int fib_mod(int n, int m){
    int prev = 0;
    int last = 1;
    if (n == 0) return 0;
    if (n == 1) return 1;
    for (int i = 0; i < n - 1; ++i) {
        int tmp = last;
        last = (last + prev) % m;
        prev = tmp;
    }
    return last;
}
int main(int argc, char* argv[]){
    
    int n, m;
    int res = scanf("%d%d", &n, &m);
    assert(res == 2);

    printf("%d", fib_mod(n, m));
    return 0;
}