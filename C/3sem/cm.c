#include <stdio.h>
#include <stdlib.h>
typedef int (*xcmp_t)(void *lhs, int lsz, void *rhs, int rsz);

char* merge_step(char* place_ptr, char* elem_ptr, int size) {
    //append element in array on place_ptr place
    //return pointer on next place in merge array
    for (int i = 0; i < size; ++i) {
       place_ptr[i] = elem_ptr[i];
    }
    return (place_ptr + size);
}

char* arr_ptr(char* arr, int idx, int* sizes) {
    for (int i = 0; i < idx; ++i) {
        arr += sizes[i];
    }
    return arr;
}

void merge(char* mem, int * sizes, int left, int middle, int right, int offset, int mid_offset, xcmp_t cmp) {
    int size_merge = 0;
    char* merge_arr;
    char* merge_ptr;
    int i = 0;
    int merge_sizes[right - left + 1] = {};

    int lhs = left, rhs = middle + 1;
    char* left_ptr = mem + offset;
    char* right_ptr = mem + mid_offset;


    for (int i = left; i <= right; ++i) {
        size_merge += sizes[i];
    }

    merge_arr = malloc(size_merge);
    merge_ptr = merge_arr;
    while (lhs <= middle && rhs <= right) {
        if (cmp(right_ptr, sizes[rhs], left_ptr, sizes[lhs]) > 0) {
            merge_ptr = merge_step(merge_ptr, left_ptr, sizes[lhs]);
            merge_sizes[i] = sizes[lhs];
            left_ptr += sizes[lhs];
            lhs++;
        } else {
            merge_ptr = merge_step(merge_ptr, right_ptr, sizes[rhs]);
            merge_sizes[i] = sizes[rhs];
            right_ptr += sizes[rhs];
            rhs++;
        }
        i++;
    }
    while (lhs <= middle) {
        merge_ptr = merge_step(merge_ptr, left_ptr, sizes[lhs]);
        merge_sizes[i] = sizes[lhs];
        left_ptr += sizes[lhs];
        lhs++;
        i++;
    }
    while (rhs <= right) {
        merge_ptr = merge_step(merge_ptr, right_ptr, sizes[rhs]);
        merge_sizes[i] = sizes[rhs];
        right_ptr += sizes[rhs];
        rhs++;
        i++;
    }

    left_ptr = mem + offset;

	for (int i = left; i <= right; ++i) {
		sizes[i] = merge_sizes[i - left];
    }
    for (int i = 0; i < size_merge; ++i) {
        left_ptr[i] = merge_arr[i];
    }

    free(merge_arr);
}

void merge_sort_imp(void *mem, int *sizes, int left, int right, int offset, xcmp_t cmp);

void xmsort(void *mem, int *sizes, int nelts, xcmp_t cmp) {
    char* cmem = (char*) mem;
    
    merge_sort_imp(cmem, sizes, 0, nelts - 1, 0, cmp);
}

void merge_sort_imp(void *mem, int *sizes, int left, int right, int offset, xcmp_t cmp) {
    int middle = 0;
    int mid_offset = offset;
    if (left >= right) return;
    middle = (left + right) / 2;

    for (int i = left; i <= middle; ++i) mid_offset += sizes[i];
    
    merge_sort_imp(mem, sizes, left, middle, offset, cmp);
    merge_sort_imp(mem, sizes, middle + 1, right, mid_offset, cmp);
    merge(mem, sizes, left, middle, right, offset, mid_offset, cmp);
}