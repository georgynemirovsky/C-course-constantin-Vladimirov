#include <stdio.h>
#include <string.h>
#include <regex.h>

const char* cregex = "^[a-zA-Z0-9.]*+@[a-zA-Z]*+\\.([a-zA-Z])*$";

int main() {
    char adress[1025];

    if (fgets(adress, 1025, stdin) == NULL) {
        fprintf(stderr, "too small buffer\n");
        return 1;
    }

    regex_t regex;
    regcomp(&regex, cregex, 0);
    int res = regexec(&regex, adress, 0, NULL, 0);

    if (res == 0) printf("1\n");
    else printf("0\n"); 
    regfree(&regex);
    return 0;
}