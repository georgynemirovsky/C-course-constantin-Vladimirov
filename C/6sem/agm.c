int foo(int * x, int y, int z) {
    int i = 0;
    if (z == 0) return 0;
    int eax = z - 1;
    if (eax < 0) return z;

    while (x[eax] > y) {
        x[eax + 1] = x[eax];
        eax--;
        if (eax < 0) return 0;
    }

    return eax + 1;

}