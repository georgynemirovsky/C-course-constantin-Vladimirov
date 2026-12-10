#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

struct node_t {
    struct node_t* next;
    int data;
};

int list_is_a_loop(struct node_t *top);

void add(struct node_t ** top, int val) {
    struct node_t* node = calloc(1, sizeof(struct node_t));
    node->data = val;
    if (*top == NULL) {
        *top = node;
        return;
    }

    struct node_t *p = *top;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = node;
}

void make_loop(struct node_t ** top, int size_list) {
    if (size_list < 6) return;

    struct node_t * tmp = (*top)->next, *p = *top;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = tmp;
}

void print_linked_list(struct node_t* list) {
    while (list != NULL) {
        printf("%d ", list->data);
        list = list->next;
    }
}

int main() {
    int n = 0, val; 
    scanf("%d", &n);

    struct node_t * top = NULL;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &val);
        add(&top, val);
    }

    make_loop(&top, n);
    printf("%d", list_is_a_loop(top));
    return 0;
}

int list_is_a_loop(struct node_t *top) {
    if (top == NULL || top->next == NULL) return 0;
    struct node_t* rabbit = top->next;
    struct node_t* turtle = top;

    while (rabbit != turtle) {
        if (rabbit->next == NULL || rabbit->next->next == NULL) {
            return 0;
        }
        rabbit = rabbit->next->next;
        turtle = turtle->next;
    }

    int i = 1;
    turtle = turtle->next;
    while (turtle != rabbit) {
        turtle = turtle->next;
        i++;
    }
    return i;
}