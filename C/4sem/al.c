#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

struct node_t {
  struct node_t *next;
  int data;
};

void append(struct node_t** top, int val) {

    struct node_t* p;

    struct node_t* node = malloc(sizeof(struct node_t));
    node->data = val;
    node->next = NULL;

    if (*top == NULL) {
        *top = node;
    } else {
        p = *top;
        while (p->next != NULL) {
            p = p->next;
        }

        p->next = node;
    }
}

void append_node (struct node_t** top, struct node_t* node) {
    struct node_t* p;
    if (*top == NULL) {
        *top = node;
        return;
    }
    
    p = *top;
    while (p->next != NULL) {
        p = p->next;
    }

    p->next = node;
}

void delete_list(struct node_t *top) {
    struct node_t *tmp;
    while (top != NULL) {
        tmp = top->next;
        free(top);
        top = tmp;
    }
}

struct node_t *read_list(FILE *inp) {
    struct node_t *top_even = NULL, *top_odd = NULL;

    for (;;) {
        int res, n;
        res = fscanf(inp, "%d", &n);
        if (res == EOF) break;

        if (n % 2 == 0) {
            append(&top_even, n);
        } else {
            append(&top_odd, n);
        }
    }
    if (!top_odd) return top_even;

    append_node(top_even, top_odd);

    return top_even;
}

int main() {
    struct node_t *top = NULL;
    top = read_list();
    delete_list(top);
    return 0;
}