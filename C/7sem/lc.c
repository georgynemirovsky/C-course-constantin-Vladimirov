#include <stdio.h>
#include <stdlib.h>

struct node_t {
    struct node_t* prev;
    struct node_t* next;

    struct node_t* hnext;
    int data;
};

struct list_t {
    struct node_t* head;
    struct node_t* tail;
    unsigned len;
    unsigned capacity;
};

struct cache_t {
    struct node_t* buckets[10000];
    struct list_t *list;
};

void print_list(struct list_t* list);
struct list_t* create_list();
void add_on_head(int val, struct list_t* list);
void add_on_tail(int val, struct list_t* list);
int pop_by_value(int val, struct list_t* list);
int pop_from_tail(struct list_t * list);
int pop_from_head(struct list_t* list);
void delete_list(struct list_t* list);
void put_in_head(struct list_t * list, struct node_t* node);

void print_list(struct list_t* list) {
    struct node_t* tmp = list->head;
    while (tmp != NULL) {
        printf("%d ", tmp->data);
        tmp = tmp->next;
    }
}

struct list_t* create_list() {
    struct list_t* list = calloc(1, sizeof(struct list_t));
    return list;
}

void add_on_head(int val, struct list_t* list) {
    struct node_t* node = calloc(1, sizeof(struct node_t));
    node->data = val;
    (list->len)++;

    if (list->head == NULL) {
        (list->head) = node;
        (list->tail) = (list->head);
        return;
    }

    node->next = (list->head);
    (list->head->prev) = node;
    (list->head) = node;
}

void add_on_tail(int val, struct list_t* list) {
    struct node_t* node = calloc(1, sizeof(struct node_t));
    node->data = val;
    (list->len)++;

    if (list->head == NULL) {
        (list->head) = node;
        (list->tail) = (list->head);
        return;
    }

    node->prev = list->tail;
    list->tail->next = node;
    list->tail = node;
}

int pop_by_value(int val, struct list_t* list) {
    struct node_t * tmp = list->head;
    if (list->head == NULL) return -1;

    while (tmp != NULL && tmp->data != val) {
        tmp = tmp->next;
    }

    // val not in lsit
    if (tmp == NULL) return -1;

    // val in head
    if (tmp->prev == NULL) {
        pop_from_head(list);
        return val;
    } 

    // val in tail
    if (tmp->next == NULL) {
        pop_from_tail(list);
        return val;
    }

    tmp->prev->next = tmp->next;
    tmp->next->prev = tmp->prev;
    list->len--;
    free(tmp);
    return val;
}

int pop_from_tail(struct list_t * list) {
    if (list->len == 0) return -1;
    list->len--;
    int data = list->tail->data;

    if (list->head == list->tail) {
        free(list->head);
        list->head = list->tail = NULL;
        return data;
    }

    struct node_t *tmp = list->tail->prev;
    tmp->next = NULL;
    free(list->tail);

    list->tail = tmp;
    return data;
}

int pop_from_head(struct list_t* list) {
    if (list->len == 0) return -1;
    list->len--;
    int data = list->head->data;

    if (list->head == list->tail) {
        free(list->head);
        list->head = list->tail = NULL;
        return data;
    }

    struct node_t *tmp = list->head->next;
    tmp->prev = NULL;
    free(list->head);

    list->head = tmp;
    return data;
}

int pop_by_ptr(struct list_t* list, struct node_t* node) {
    if (list->len == 0) return -1;
    
    if (list->head == node) {
        return pop_from_head(list);
    }
    if (list->tail == node) {
        return pop_from_tail(list);
    }

    int data = node->data;
    list->len--;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    free(node);
    return data;
}

void put_in_head(struct list_t * list, struct node_t* node) {
    if (node == list->head) return;

    if (node == list->tail) {
        list->tail = list->tail->prev;
        list->tail->next = NULL;
    } else {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }

    node->next = list->head;
    node->prev = NULL;
    list->head->prev = node;
    list->head = node;
}

int rewrite_new_val(int val, struct list_t* list) {
    put_in_head(list, list->tail);
    int prev = list->head->data;
    list->head->data = val;
    return prev;
}

void delete_list(struct list_t* list) {
    while (list->tail != NULL) {
        pop_from_tail(list);
    }
    free(list);
}

struct node_t* in_cache(int val, struct cache_t* cache) {
    int key = val % 10000;
    if (cache->buckets[key] == NULL) return NULL;
    struct node_t* tmp = cache->buckets[key];
    while (tmp) {
        if (tmp->data == val) return tmp;
        tmp = tmp->hnext;
    }

    return NULL;
}

void forget_prev_key(int val, struct cache_t* cache) {
    int key = val % 10000;

    struct node_t* p = cache->buckets[key];

    if (p->data == val) {
        cache->buckets[key] = p->hnext;
        return;
    }

    struct node_t* prev = NULL;
    while (p) {
        if (p->data == val) {
            prev->hnext = p->hnext;
            return;
        }
        prev = p;
        p = p->hnext;
    }
}

void add_on_hash_top(int val, struct node_t* node, struct cache_t* cache) {
    if (node == NULL) {
        node = calloc(1, sizeof(struct node_t));
        node->data = val;
    }
    node->hnext = cache->buckets[val % 10000];
    cache->buckets[val % 10000] = node;
}

int change_in_cache(int val, struct cache_t* cache) {
    struct node_t* tmp = in_cache(val, cache);
    if (tmp) {
        put_in_head(cache->list, tmp);
        return 1;
    }

    if (cache->list->capacity <= cache->list->len) {
        forget_prev_key(cache->list->tail->data, cache);
        rewrite_new_val(val, cache->list);
    } else {
        add_on_head(val, cache->list);
    }
    add_on_hash_top(val, cache->list->head, cache);
    return 0;
}

int main() {
    struct cache_t* cache = calloc(1, sizeof(struct cache_t));
    cache->list = create_list();
    int sum = 0, n, val;
    scanf("%d", &(cache->list->capacity));
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &val);
        sum += change_in_cache(val, cache);
    }

    printf("%d", sum);
    delete_list(cache->list);
    free(cache);
    return 0;
}