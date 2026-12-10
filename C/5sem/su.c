#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int compare(char* needle, char* word) {
    while (*needle != '\0') {
        if (tolower(*needle) != tolower(*word)) return 0;
        needle++;
        word++;

    }
    return 1;
}
char * strstrci(char const * needle, char const * haystack) {
    int needle_len = strlen(needle);
    int haystack_len = strlen(haystack);
    for (int i = 0; i < haystack_len - needle_len + 1; ++i) {
        if (compare(needle, haystack + i)) return haystack + i;
    }
    return NULL;
}

int main() {
    return 0;
}