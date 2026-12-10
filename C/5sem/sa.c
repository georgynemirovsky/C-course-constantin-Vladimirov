#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *strcat_r(char *dest, const char *src, int *bufsz) {
    int src_len = strlen(src);
    int dest_len = strlen(dest);

    if (dest_len + src_len + 1 <= (*bufsz)) {
        for (int i = 0; i < src_len; ++i) {
            dest[dest_len + i] = src[i];
        }
        dest[dest_len + src_len] = '\0';
        return dest;
    }

    (*bufsz) = dest_len + src_len + 1;

    char* tmp = realloc(dest, *bufsz);

    if (tmp == NULL) {
        fprintf(stderr, "cannot realloc\n");
    }

    for (int i = 0; i < src_len; ++i) {
        tmp[dest_len + i] = src[i];
    }
    tmp[dest_len + src_len] = '\0';
    return tmp;
}

int main() {
    printf("%d", strlen("\0"));
    return 0;
}