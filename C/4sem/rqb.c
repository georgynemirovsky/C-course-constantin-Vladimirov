#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct tree_t {
    struct tree_t* parent;
    struct tree_t* left;
    struct tree_t* right;
    char color;
    int data;
};


struct tree_t* rotate_right(struct tree_t* root, struct tree_t* top) {
    struct tree_t * tmp = top->left;
    if (tmp->right) tmp->right->parent = top;
    top->left = tmp->right;
    tmp->right = top;
    tmp->parent = top->parent;
    top->parent = tmp;
    if (!(tmp->parent)) root = tmp;
    else if (tmp->parent->left == top) tmp->parent->left = tmp;
    else tmp->parent->right = tmp;
    return root;
}

struct tree_t* rotate_left(struct tree_t *root, struct tree_t* top) {
    struct tree_t * tmp = top->right;
    if (tmp->left) tmp->left->parent = top;
    top->right = tmp->left;
    tmp->parent = top->parent;
    tmp->left = top;
    top->parent = tmp;
    if (!(tmp->parent)) root = tmp;
    else if (tmp->parent->left == top) tmp->parent->left = tmp;
    else tmp->parent->right = tmp;
    return root;
}

struct tree_t* fix_rotation(struct tree_t *root, struct tree_t *node, struct tree_t* par, struct tree_t* grandpar) {
    grandpar->color = 1;
    if (grandpar->left == par) {
        if (par->right == node) {
            root = rotate_left(root, par);
            node->color = 0;
        } else {
            par->color = 0;
        }
        root = rotate_right(root, grandpar);
    } else {
        if (par->left == node) {
            root = rotate_right(root, par);
            node->color = 0;
        } else {
            par->color = 0;
        }
        root = rotate_left(root, grandpar);
    }
    return root;
}

struct tree_t* fix_rb_inv(struct tree_t *root, struct tree_t *node, struct tree_t* par) {
    if (par == NULL) {
        node->color = 0;
        return root;
    }
    if (par->color == 0) return root;

    if (par == root) {
        par->color = 0;
        return root;
    }
    struct tree_t *grandparent = par->parent;
    struct tree_t *uncle;

    if (grandparent->left == par) uncle = grandparent->right;
    else uncle = grandparent->left;

    if (uncle == NULL || uncle->color == 0) {
        root = fix_rotation(root, node, par, grandparent);
        return root;
    }

    par->color = 0;
    uncle->color = 0;

    grandparent->color = 1;

    root = fix_rb_inv(root, grandparent, grandparent->parent);

    return root;
}

void add_tree(struct tree_t ** top, int val) {
    struct tree_t * node = calloc(1, sizeof(struct tree_t));
    node->data = val;
    node->color = 1;

    if (*top == NULL) {
        node->color = 0;
        *top = node;
        return;
    }
    struct tree_t *p = *top;
    struct tree_t *par = NULL;

    while (p) {
        par = p;
        if (val >= p->data) {
            p = p->right;
        } else {
            p = p->left;
        }
    }

    node->parent = par;
    if (val >= par->data) {
        par->right = node;
    } else {
        par->left = node;
    }

    *top = fix_rb_inv(*top, node, par);
    (*top)->color = 0;
}

void delete_tree(struct tree_t** top) {
    if (*top == NULL) return;

    struct tree_t * left = (*top)->left;
    struct tree_t * right = (*top)->right;

    free(*top);
    (*top) = NULL;

    delete_tree(&left);
    delete_tree(&right);
}

int reqwest(struct tree_t *root, int l, int r) {
    if (root == NULL) return 0;
    int counter = 0;
    if (root->data >= l && root->data <= r) {
        counter++;
        counter += reqwest(root->right, l, r);
        counter += reqwest(root->left, l, r);
    } 
    else if (root->data < l) counter += reqwest(root->right, l, r);
    else counter += reqwest(root->left, l, r);
    return counter;
}

int main() {
    int n = 0, val, n_req, l, r;
    scanf("%d", &n);
    struct tree_t* rb_tree = NULL;

    for (int i = 0; i < n; ++i) {
        scanf("%d", &val);
        add_tree(&rb_tree, val);
    }

    scanf("%d", &n_req);

    int * ans = calloc(n_req, sizeof(int));

    for (int i = 0; i < n_req; i++) {
        scanf("%d %d", &l, &r);
        ans[i] = reqwest(rb_tree, l, r);
    }

    for (int i = 0; i < n_req; ++i) {
        printf("%d ", ans[i]);
    }

    delete_tree(&rb_tree);
    free(ans);
    return 0;
}