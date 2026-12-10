#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define P 1000003
#define M 100003
#define R 257
#define A 1000
#define B 12345

struct node_t {
    struct node_t* next;
    char* key;
    int value;
};

struct hash_table_t {
    struct node_t* bucket[M];
};

void print_list(struct node_t * top) {
    while (top) {
        if (top->next) printf("%s->", top->key);
        else printf("%s", top->key);
        top = top->next;
    }
}

void copy(char** res, char* val) {
    int len = 0;
    while (val[len] != '\0') {
        len++;
    }

    *res = malloc(len + 1);

    if (!(*res)) {
        fprintf(stderr, "out of memory");
        abort();
    }
    (*res)[len] = '\0';
    
    for (int i = 0; i < len; ++i) {
        (*res)[i] = val[i];
    }
}

void add_list(struct node_t ** top, char* val) {

    struct node_t * p = *top;

    while (p) {
        if (strcmp(p->key, val) == 0) {
            p->value++;
            return;
        }
        p = p->next;
    }

    struct node_t * node = calloc(1, sizeof(struct node_t));

    copy(&(node->key), val);
    node->next = *top;
    node->value = 1;

    *top = node;
}

void pop_list(struct node_t ** top) {
    free((*top)->key);
    struct node_t * tmp = (*top)->next;
    free(*top);
    *top = tmp;
}

int find_in_list(const struct node_t *top, char* key) {
    while (top) {
        if (strcmp(top->key, key) == 0) return top->value;
        top = top->next;
    }
    return 0;
}

void delete_list(struct node_t **top) {
    while ((*top) != NULL) {
        pop_list(top);
    }
}

int h_int(int hash) {
    return (A * hash + B) % P % M;
}

int get_hash_t(const char* str) {
    int hash = 0, i = 0;
    while (str[i] != '\0') { 
        hash = (hash * R + (unsigned char)(str[i])) % P;
        i++;
    }

    return h_int(hash);
}

void print_hash_table(const struct hash_table_t * dict) {
    for (int i = 0; i < M; ++i) {
        if (dict->bucket[i]) {
            print_list(dict->bucket[i]);
            printf(" %d\n", i);
        }
    }
}

void add_in_hash_table(struct hash_table_t* dict, char* key) {
    int hash = get_hash_t(key);
    add_list(dict->bucket + hash, key);
}

int get_hash_value(const struct hash_table_t* dict, char* key) {
    int hash = get_hash_t(key);

    int val = find_in_list(dict->bucket[hash], key);
    return val;
}

void delete_hash_table(struct hash_table_t* dict) {
    for (int i = 0; i < M; ++i) {
        delete_list(dict->bucket + i);
    }
    free(dict);
}

void read_line(struct hash_table_t* dict, int len) {
    char * line = malloc(len + 1);
    line[len] = '\0';
    int i = 0, start = 0;
    while (i < len) {
        scanf("%c", line + i);
        if (line[i] == ' ') {
            line[i] = '\0';
            add_in_hash_table(dict, line + start);
            start = i + 1;
        }
        i++;
    }

    add_in_hash_table(dict, line + start);

    free(line);
}

int main() {
    int n, nwords;
    scanf("%d %d", &nwords, &n);
    int res[nwords] = {};
    getchar();
    struct hash_table_t* dict = calloc(1, sizeof(struct hash_table_t));

    char * word = malloc(n + 1);

    if (!word) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    // int word_len = 0;

    // for (int i = 0; i < n; ++i) {
    //     scanf("%c", word + word_len);
    //     if (word[word_len] == ' ') {
            
    //     }
    //     word
    // }

    read_line(dict, n);

    scanf("%d", &n);
    // getchar();
    for (int i = 0; i < nwords; ++i) {
        scanf("%s", word);
        res[i] = get_hash_value(dict, word);
    }

    for (int i = 0; i < nwords; ++i) {
        printf("%d ", res[i]);
    }
    // print_hash_table(dict);

    delete_hash_table(dict);
    free(word);
    return 0;
}