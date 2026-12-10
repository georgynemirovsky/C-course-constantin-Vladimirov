#include <stdio.h>
#include <stdlib.h>
#include "func.h"

typedef int (*get_hash_t)(const char *s);

int ncollisions(char **strs, int n, get_hash_t f) {
    int arr[HASH_MAX] = {};
    int collisions = 0;
    for (int i = 0; i < n; ++i) {
    	int hash = f(*(strs + i));
        arr[hash]++;
        if (arr[hash] > 1) collisions++;
    }
    return collisions;
}