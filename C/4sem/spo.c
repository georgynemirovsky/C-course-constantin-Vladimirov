#include <stdio.h>
#include <stdlib.h>

struct tree_t {
    struct tree_t *left;
    struct tree_t *right;
    int data;
};

struct stacknode {
    struct stacknode* next;
    struct tree_t *data;
};

void push(struct stacknode** stack, struct tree_t* node) {
    struct stacknode * tmp = calloc(1, sizeof(struct stacknode));
    tmp->next = *stack;
    tmp->data = node;
    *stack = tmp;
}

struct tree_t* pop(struct stacknode **stack) {
    struct tree_t* data = (*stack)->data;
    struct stacknode * tmp = (*stack)->next;
    free(*stack);
    *stack = tmp;
    return data;
}

void print_pre(struct tree_t *top) {
    struct stacknode * stack = NULL;
    struct tree_t * tmp = NULL;
    push(&stack, top);
    while (stack != NULL) {
        tmp = pop(&stack);
        printf("%d ", tmp->data);
        if (tmp->left != NULL) push(&stack, tmp->left);
        if (tmp->right != NULL) push(&stack, tmp->right);
    }
}

int main() {
    return 0;
}