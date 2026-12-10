#include <stdio.h>
#include <stdlib.h>

struct tree_t {
    struct tree_t* left;
    struct tree_t* right;
    int data;
};

struct tree_t* make_tree(struct tree_t ** root, int * po, int * io, int lpo) {
    *root = calloc(1, sizeof(struct tree_t));
    (*root)->data = po[0];

    // printf("%d ", lpo);
    if (lpo == 1) return (*root);

    int i = 0;
    while (po[0] != io[i]) i++;

    if (i > 0) make_tree(&((*root)->left), po + 1, io, i);
    if (lpo - 1 - i > 0) make_tree(&((*root)->right), po + i + 1, io + i + 1 , lpo - i - 1);
    return *root;
}

void print_postorder_tree(struct tree_t * root) {
    if (root->left != NULL) print_postorder_tree(root->left);
    if (root->right != NULL) print_postorder_tree(root->right);

    printf("%d ", root->data);
}

void delete_tree(struct tree_t *top) {
    if (top == NULL) return;
    struct tree_t * left = NULL, *right = NULL;
    if (top->left) left = top->left;
    if (top->right) right = top->right;

    free(top);

    delete_tree(left);
    delete_tree(right);
}

int main() {
    int n;
    scanf("%d", &n);

    int * preorder = malloc(n * sizeof(int));
    int * inorder = malloc(n * sizeof(int));

    for (int i = 0; i < n; ++i) {
        scanf("%d", preorder + i);
    }

    for (int i = 0; i < n; ++i) {
        scanf("%d", inorder + i);
    }

    struct tree_t * tree = NULL;
    make_tree(&tree, preorder, inorder, n);

    print_postorder_tree(tree);

    delete_tree(tree);
    return 0;
}