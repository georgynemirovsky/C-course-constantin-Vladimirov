#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <regex.h>

char* read_word() {
    int word_len;
    scanf("%d", &word_len);
    getchar();
    char* word = malloc(word_len + 1);
    if (fgets(word, word_len + 1, stdin) == NULL) return NULL;
    getchar();
    return word;
}

void swap (char* a, char *b) {
    char tmp = *a;
    *a = *b;
    *b = tmp;
}

void invert_word(char* left, char* right) {
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

char* invert_mask_words(char* text, const char* mask) {
    regex_t regex;
    size_t MAX_MATCHES = strlen(text);
    regmatch_t matches[1];
    int res = regcomp(&regex, mask, REG_EXTENDED);
    if (res != 0) {
        printf("error mask\n");
        return NULL;
    }
    char* start = text;
	char* end;
    res = regexec(&regex, text, 1, matches, 0);
    while (!res) {
    	end = start + matches[0].rm_eo - 1;
        start += matches[0].rm_so;
        invert_word(start, end);
        start = end + 1;
        res = regexec(&regex, start, 1, matches, 0);
    }
    regfree(&regex);
    return text;
}

int main() {
    char* mask = read_word();
    char* text = read_word();

    if (mask == NULL || text == NULL) {
        fprintf(stderr, "error enter\n");
        return 1;
    }

    text = invert_mask_words(text, mask);
    if (text == NULL) {
        fprintf(stderr, "cannot inver\n");
        return 1;
    }

    printf("%s", text);
    free(mask);
    free(text);

    return 0;
}