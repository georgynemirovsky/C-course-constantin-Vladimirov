#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct tree_t {
    struct tree_t *left;
    struct tree_t *right;
    int data;
};

int is_bst(struct tree_t* top, int l, int r) {
    int lres = 1, rres = 1;
    if (top->data < l || top->data > r) return 0;
    if (top->left != NULL) lres = is_bst(top->left, l, top->data);
    if (top->right != NULL) rres = is_bst(top->right, top->data, r);
    return (lres && rres) ? 1 : 0;
}

int check_is_bst(struct tree_t *top) {
    return is_bst(top, INT_MIN, INT_MAX);
}

int main() {
    return 0;
}