typedef int (*cmp_t)(const void *lhs, const void *rhs);

void *cbsearch(const void *key, const void *base, int num, int size, cmp_t cmp) {
    int lhs = 0, rhs = num - 1;
    while (lhs <= rhs) {
        middle = lhs + (rhs - lhs) / 2;

        char* middle_ptr = (char*)base + size * middle;

        if (cmp(middle_ptr, key) == 0) return (void*) middle_ptr;
        if (cmp(middle_ptr, key) < 0) lhs = middle + 1;
        else rhs = middle - 1;
    }
    return NULL;
}