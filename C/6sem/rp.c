#include <stdio.h>
#include <string.h>
#include <fenv.h>

unsigned as_uint(float f, unsigned* exp, unsigned * mantissa) {
    unsigned u;
    memcpy(&u, &f, sizeof(unsigned));
    *exp = u << 1 >> 24;
    *mantissa = u << 9 >> 9;
    return u;
}

int main() {
    float a, b;
    unsigned uexp, dexp, um, dm;
    scanf("%f %f", &a, &b);
    fesetround(FE_TOWARDZERO);
    as_uint(a / b, &uexp, &um);

    if (a / b > 0) fesetround(FE_UPWARD);
    else fesetround(FE_DOWNWARD);
    as_uint(a / b, &dexp, &dm);

    if (um == dm && uexp == dexp) printf("0x%x 0x%x", uexp, um);
    else printf("0x%x 0x%x 0x%x 0x%x", uexp, um, dexp, dm);
    return 0;
}