#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void patpreproc(char const * needle, int * needle_lps);
char * strstrci(char const * needle, int const * needle_lps, char const * haystack);

void patpreproc(char const * needle, int * needle_lps) {
    int i = 1, j = 0;
    needle_lps[0] = 0;
    // needle_lps[1] = (needle[0] == needle[1]) ? 1 : 0;
    while (needle[i + 1] != '\0') {
        if (needle[i] == needle[j]) {
            needle_lps[i] = j + 1;
            j++;
            i++;
        } else {
            if (j == 0) {
                needle_lps[i] = 0;
                i++;
            } else {
                j = needle_lps[j - 1];
            }
        }
    }
}

char * strstrci(char const * needle, int const * needle_lps, char const * haystack) {
    int needle_len = strlen(needle);
    int line_len = strlen(haystack);
    int n_idx = 0, h_idx = 0;
    while (line_len >= h_idx - n_idx + needle_len) {
        if (tolower(needle[n_idx]) == tolower(haystack[h_idx])) {
            n_idx++;
            h_idx++;
            if (n_idx == needle_len) return haystack + h_idx - needle_len;
        } else {
            if (n_idx == 0) {
                h_idx++;
            } else {
                n_idx = needle_lps[n_idx - 1];
            }
        }
    }
    return NULL;
}

int main() {
    char buf[50001];
    scanf("%s", buf);
    getchar();
    int pi[strlen(buf)];

    patpreproc(buf, pi);

    return 0;
}