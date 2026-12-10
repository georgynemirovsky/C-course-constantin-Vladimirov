#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned as_uint(float f) {
    unsigned u;
    memcpy(&u, &f, sizeof(unsigned));
    return u;
}

float as_float(unsigned u) {
    float f;
    memcpy(&f, &u, sizeof(float));
    return f;
}

float invert_bits(float f) {
    unsigned u = as_uint(f);
    
    for (int i = 1; i < 23; i += 2) {
        u = u ^ (1u << i);
    }

    return as_float(u);
}

int main() {
    float a;
    scanf("%f", &a);
    
    printf("%.5f", invert_bits(a));

    return 0;
}