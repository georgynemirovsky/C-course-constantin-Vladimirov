#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char* read_text(int len) {
    char* text = malloc(len + 1);
    text[len] = '\0';

    if (fgets(text, len + 1, stdin) == NULL) {
        fprintf(stderr, "fals enter\n");
        return NULL;
    }

    return text;
}

char* swap_word(char* word, char* text, int word_len) {
    char* start;
    start = strstr(text, word);
    while (start != NULL) {
        for (int i = 0; i < word_len; ++i) {
            start[i] = word[word_len - i - 1];
        }
        start = strstr(start + word_len, word);
    }

    return text;
}

int main() {
    int word_len, text_len;
    char *word, *text;

    scanf("%d", &word_len);
    getchar();
    word = read_text(word_len);
    scanf("%d", &text_len);
    getchar();
    text = read_text(text_len);

    text = swap_word(word, text, word_len);

    for (int i = 0; i < text_len; ++i) {
        printf("%c", text[i]);
    }

    free(word);
    free(text);
    return 0;
}