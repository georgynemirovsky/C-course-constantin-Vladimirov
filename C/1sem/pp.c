#include <stdio.h>
#include <assert.h>

int pizano_len(long long m){
    long long len = 1, last = 1, prev = 1;
    while (!(last == 1 && prev == 0)){
        len++;
        long long tmp = last;
        last = (last + prev) % m;
        prev = tmp;
    }

    return len;
}
void fib_mod_pis_len(long long n, long long m){
    long long prev = 0;
    long long last = 1;
    long long len = pizano_len(m);
    n = n % len;
    if (n <= 1) {printf("%lld %lld", n, len); return;}
    for (int i = 0; i < n - 1; ++i) {
        long long tmp = last;
        last = (last + prev) % m;
        prev = tmp;
    }
    printf("%lld %lld", last, len);
}

int main(int argc, char* argv[]){
    
    long long n, m;
    int res = scanf("%lld %lld", &n, &m);
    assert(res == 2);

    fib_mod_pis_len(n, m);
    return 0;
}