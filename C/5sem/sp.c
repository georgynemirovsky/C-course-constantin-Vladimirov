#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* strcat_r(char *dest, const char *src, int *bufsize) {
    int dest_len = strlen(dest);
    int src_len = strlen(src);
    if (dest_len + src_len + 1 <= (*bufsize)) {
        strcat(dest, src);
        return dest;
    }

    while (*bufsize < dest_len + src_len + 1) {
        (*bufsize) *= 2;
    }

    char* tmp = realloc(dest, *bufsize);
    if (tmp == NULL) return NULL;
    strcat(tmp, src);
    return tmp;
}

char *replace(char *str, char const *from, char const *to) {
    int from_len = strlen(from), to_len = strlen(to);
    int bufsz = strlen(str);
    int res_len = 0;
    char* res = malloc(bufsz);
    res[0] = '\0';
    char* left = str;
    char* right = strstr(str, from);

    while (right != NULL) {
        *right = '\0';
        res = strcat_r(res, left, &bufsz);
        res = strcat_r(res, to, &bufsz);
        left = right + from_len;
        right = strstr(left, from);
    }
    res = strcat_r(res, left, &bufsz);

    return res;
}

int main() {
    
    return 0;
}