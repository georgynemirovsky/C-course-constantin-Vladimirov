#include <stdio.h>
#include <stdlib.h>

typedef int (*generator_t)(int);
unsigned cycle_len(generator_t gen);

int train_gen(int x) {
    return (x + 2) % 5 + 3;
}

struct node_t {
    struct node_t* next;
    int data;
};

void delete_list(struct node_t* top) {
    struct node_t* tmp;
    while (top != NULL) {
        tmp = top->next;
        free(top);
        top = tmp;
    }
}

int add_check_loop(struct node_t ** top, int val) {
    struct node_t * node = calloc(1, sizeof(struct node_t)), *p = *top;
    int place = 0;
    node->data = val;
    if (*top == NULL) {
        *top = node;
        return -1;
    }

    while (p->next != NULL) {
        if (p->data == node->data) {
            free(node);
            return place;
        }
        p = p->next;
        place++;
    }

    if (p->data == node->data) {
        free(node);
        return place;
    }

    p->next = node;
    return -1;

}

int len_of_loop(struct node_t* top, int place) {
    int len = 0;
    for (int i = 0; i < place; ++i) {
        top = top->next;
    }

    while (top != NULL) {
        top = top->next;
        len++;
    }
    return len;
}

unsigned cycle_len(generator_t gen) {
    int x = 0;
    struct node_t* top = NULL;
    for(;;) {
        int place = add_check_loop(&top, x);
        if (place != -1) {
            int len = len_of_loop(top, place);
            delete_list(top);
            return len;
        }
        x = gen(x);
    }
}

int main() {
    printf("%d", cycle_len(train_gen));
}