#include <stdio.h>
#include <stdlib.h>

struct node_t {
    struct node_t* next;
    int data;
};

void add(struct node_t ** top, int val) {
    struct node_t * node = calloc(1, sizeof(struct node_t));
    node->data = val;

    if (*top == NULL) {
        *top = node;
        return;
    }

    struct node_t * p = *top;

    if (p->data > node->data) {
        node->next = *top;
        *top = node;
        return;
    }

    while (p->next != NULL && p->next->data < node->data) {
        p = p->next;
    }

    node->next = p->next;
    p->next = node;
}

void print_linked_list(struct node_t* list) {
    while (list != NULL) {
        printf("%d ", list->data);
        list = list->next;
    }
}

void delete_list(struct node_t* top) {
    struct node_t* tmp;
    while (top != NULL) {
        tmp = top->next;
        free(top);
        top = tmp;
    }
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int main() {
    int n, max = 0;
    scanf("%d", &n);
    int * arr = malloc(n * sizeof(int));
    for (int i = 0; i < n; ++i) {
        scanf("%d", arr + i);
        if (i == 0) max = arr[0];
        else if (max < arr[i]) max = arr[i];
    }

    int size_bucket = max / n;
    struct node_t ** buckets = calloc(n, sizeof(struct node_t *));

    for (int i = 0; i < n; ++i) {
        int num_bucket = arr[i] / size_bucket;
        add(buckets + min(num_bucket, n - 1), arr[i]);
    }

    for (int i = 0; i < n; ++i) {
        print_linked_list(buckets[i]);
        printf("%d ", 0);
        delete_list(buckets[i]);
    }

    free(arr);
    free(buckets);
    return 0;
}