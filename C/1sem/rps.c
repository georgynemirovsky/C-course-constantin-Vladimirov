#include <stdio.h>
#include <assert.h>

unsigned super_pow_mod(unsigned a, unsigned b, unsigned n);
unsigned fast_pow_mod(unsigned a, unsigned b, unsigned n);

int main(int argc, char* argv[])
{
    unsigned a, b, n;
    int res = scanf("%d%d%d", &a, &b, &n);
    assert(res == 3);
    printf("%u", super_pow_mod(a, b, n));
    return 0;
}

unsigned fast_pow_mod(unsigned a, unsigned b, unsigned n)
{
    unsigned prod = 1;
    unsigned mult = a % n;
    while (b > 0){
        if (b%2 == 1){
            prod = (prod * mult) % n;
            b--;
        }
        mult = (mult * mult) % n;
        b /= 2;
    }
    return prod;
}



unsigned super_pow_mod(unsigned a, unsigned b, unsigned n)
{
    unsigned prod = a % n;
    b--;
    while (b > 0){
        prod = fast_pow_mod(prod, a, n);
        b--;
    }

    return prod;
}