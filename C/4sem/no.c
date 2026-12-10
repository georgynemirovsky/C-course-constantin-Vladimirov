#include <stdio.h>
#include <stdlib.h>

struct tree_t {
    struct tree_t * left;
    struct tree_t * right;
    int data;
};

void append(struct tree_t ** root, int val) {
    struct tree_t * node = NULL;
    if (*root == NULL) {
        node = calloc(1, sizeof(struct tree_t));
        node->data = val;
        *root = node;
        return;
    }

    if (val > (*root)->data) append(&((*root)->right), val);
    else append(&((*root)->left), val);
}

void print_preorder(struct tree_t * root) {
    printf("%d ", root->data);
    if (root->left) print_preorder(root->left);
    if (root->right) print_preorder(root->right);
}

void delete_tree(struct tree_t * root) {
    if (root == NULL) return;
    struct tree_t *left = NULL, *right = NULL;
    if (root->left) left = root->left;
    if (root->right) right = root->right;
    free(root);
    delete_tree(left);
    delete_tree(right);
}

int main() {
    int n, a;
    scanf("%d", &n);

    struct tree_t* normal_tree = NULL;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a);
        append(&normal_tree, a);
    }

    print_preorder(normal_tree);
    delete_tree(normal_tree);
    return 0;
}