#include <stdio.h>
#include <stdlib.h>

int foo(int x, int y) {
    int eax = x;
    eax *= x;
    eax *= x;
    if (eax >= 0) return eax;
    y *= y;
    x += x;
    int edx = 17;
    edx -= x;
    edx -= y;
    eax += edx;
    return eax;
}

int main() {
    return 0;
}