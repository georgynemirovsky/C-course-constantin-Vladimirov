#include <stdio.h>
#include <stdlib.h>

struct node_t {
    struct node_t* next;
    int data;
};

void add(struct node_t ** top, int val) {
    struct node_t* node = calloc(1, sizeof(struct node_t));
    node->data = val;

    if (*top == NULL) {
        *top = node;
        return;
    }

    struct node_t * p = *top;
    while (p->next != NULL) {
        p = p->next;
    }

    p->next = node;
}

struct node_t * reverse(struct node_t *top) {
	struct node_t *fst, *snd;
    if (top == NULL) return NULL;
    if (top->next == NULL) return top;

	fst = top;
	snd = top->next;
    top->next = NULL;
    while (snd != NULL) {
        struct node_t *tmp = snd->next;
        snd->next = fst;
        fst = snd;
        snd = tmp;
    }
    return fst;
}

void print_list(struct node_t * top) {
    while (top != NULL) {
        printf("%d ", top->data);
        top = top->next;
    }
}

void delete_list(struct node_t * top) {
    struct node_t *tmp;
    while (top != NULL) {
        tmp = top->next;
        free(top);
        top = tmp;
    }
}
int main() {
    struct node_t *top = NULL;
    for (int i = 1; i <= 10; i++){
        add(&top, i);
    }

    top = reverse(top);
    print_list(top);
    delete_list(top);
    return 0;
}