#include <stdio.h>
#include <stdlib.h>

struct run_param {
    int start;
    int size;
};

int cmp(int* left, int* right, int x) {
    if (left[x] < right[x]) return 1;
    if (left[x] == right[x]) return 0;
    return -1;
}

void assignval(int * res, int * val, int len) {
    for (int i = 0; i < len; ++i) {
        res[i] = val[i];
    }
}

int moveright(int ** arr, int* key, int start, int last, int k, int x) {
	while (last > start && cmp(key, arr[last - 1], x) > 0){
        assignval(arr[last], arr[last - 1], k);
        last--;
	}
    return last;
}

void inssort(int ** arr, int start, int end, int last, int k, int x) {
    for (int i = last; i < end; ++i) {
        int key[k];
        int pos;
        assignval(key, arr[i], k);
        pos = moveright(arr, key,  start, i, k, x);
        assignval(arr[pos], key, k);
    }
}

int galop_right(int **arr, int l, int r, int k, int x, int key, int ** merge_arr, int merge_start) {
    int left = 0, right = r - l + 1;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[l + mid][x] < key) left = mid + 1;
        else right = mid;
    }
    for (int i = 0; i < left; ++i) {
        assignval(merge_arr[merge_start + i], arr[l + i], k);
    }

    return left;
}

int galop_left(int **arr, int l, int r, int k, int x, int key, int ** merge_arr, int merge_start) {
    int left = 0, right = r - l + 1;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[l + mid][x] <= key) left = mid + 1;
        else right = mid;
    }
    for (int i = 0; i < left; ++i) {
        assignval(merge_arr[merge_start + i], arr[l + i], k);
    }

    return left;
}

void merge(int **arr, int l, int m, int r, int k, int x) {
    int** merge_arr = malloc((1 + r - l) * sizeof(int*));
    for (int i = 0; i < r - l + 1; ++i) {
        merge_arr[i] = malloc(sizeof(int) * k);
    }

    int i = 0;
    int rhs = m + 1;
    int lhs = l;
    int lw = 0, rw = 0;
    while (lhs <= m && rhs <= r) {
        
        if (cmp(arr[rhs], arr[lhs], x) > 0) {
            assignval(merge_arr[i++], arr[rhs++], k);
            rw++;
            lw = 0;
            if (rw >= 7) {
                int galop_size = galop_right(arr, rhs, r, k, x, arr[lhs][x], merge_arr, i);
                rw = 0;
                rhs += galop_size;
                i += galop_size;
                assignval(merge_arr[i++], arr[lhs++], k);
                lw++;
            }
        } else {
            assignval(merge_arr[i++], arr[lhs++], k);
            lw++;
            rw = 0;
            if (lw >= 7) {
                int galop_size = galop_left(arr, lhs, m, k, x, arr[rhs][x], merge_arr, i);
                lw = 0;
                lhs += galop_size;
                i += galop_size;
                assignval(merge_arr[i++], arr[rhs++], k);
                rw++;
            }
        }
    }
    while (lhs <= m) {
        assignval(merge_arr[i], arr[lhs], k);
        lhs++;
        i++;
    }
    while (rhs <= r) {
        assignval(merge_arr[i], arr[rhs], k);
        rhs++;
        i++;
    }

    for (int i = l; i <= r; ++i) {
        assignval(arr[i], merge_arr[i - l], k);
    }

    for (int i = 0; i < r - l + 1; ++i) {
        free(merge_arr[i]);
    }
    free(merge_arr);
}

int getminrun(int n) {
    int r = 0;
    while (n >= 64) {
        r |= (n & 1);
        n >>= 1;
    }
    return r + n;
    // return 3;
}

void invert(int ** arr, int start, int size, int k) {
    for (int i = 0; i < size / 2; ++i) {
        int tmp[k];
        assignval(tmp, arr[i + start], k);
        assignval(arr[i + start], arr[start + size - i - 1], k);
        assignval(arr[start + size - i - 1], tmp, k);
    }
}

int run(int ** arr, int size, int start, int x, int k) {
    if (size - 1 == start) return 1;
    int run_step = arr[start + 1][x] - arr[start][x];
    int run_size = 2;
    int i = start + 2;

    if (run_step >= 0) {
        /* неубывающий ран */
        while (i < size && arr[i][x] >= arr[i - 1][x]) {
            i++; run_size++;
        }
    } else {
        /* строго убывающий ран — потом инвертируем */
        while (i < size && arr[i][x] < arr[i - 1][x]) {
            i++; run_size++;
        }
        invert(arr, start, run_size, k);
    }
    return run_size;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int merge_stack(int** arr, int k, int x, struct run_param * stack, int last) {
    if (last == 0) return 1;

    if (last == 1) {
        if (stack[last].size >= stack[last - 1].size) {
            merge(arr, stack[last - 1].start, stack[last].start - 1, stack[last].start + stack[last].size - 1, k, x);
            stack[last - 1].size += stack[last].size;
            return 1;
        } else return 2;
    }

    
    while (last > 1 && !(stack[last - 1].size > stack[last].size && stack[last - 2].size > stack[last - 1].size + stack[last].size)) {
        if (stack[last - 2].size < stack[last].size) {
            merge(arr, stack[last - 2].start, stack[last - 1].start - 1, stack[last].start - 1 , k, x);
            stack[last - 2].size += stack[last - 1].size;
            stack[last - 1].size = stack[last].size;
            stack[last - 1].start = stack[last].start;
        } else {
            merge(arr, stack[last - 1].start, stack[last].start - 1, stack[last].start + stack[last].size - 1, k, x);
            stack[last - 1].size += stack[last].size;
        }
        last--;
    }

    return last + 1;
}

void timsort(int ** arr, int n, int k, int x) {
    int minrun = getminrun(n);
    if (n <= 64) {
        inssort(arr, 0, n, 0, k, x);
        return;
    }
    struct run_param stack[n / minrun + 1];
    
    int run_start = 0, run_size, i = 0;
    while (run_start < n) {
        run_size = run(arr, n, run_start, x, k);
        if (run_size < minrun) {
            int corrminrun = min(minrun, n - run_start);
            inssort(arr,  run_start, run_start + corrminrun, run_size + run_start, k, x);
            run_size = corrminrun;
        }
        
        stack[i].start = run_start;
        stack[i].size = run_size;

        i = merge_stack(arr, k, x, stack, i);
        run_start += run_size;
    }

    for (int j = i - 1; j > 0; --j) {
        merge(arr, stack[j - 1].start, stack[j].start - 1, stack[j].start + stack[j].size - 1, k, x);
        stack[j - 1].size += stack[j].size;
    }
}

int main() {
    int n, k, x;
    int res = scanf("%d %d %d", &n, &k, &x);

    int **arr = malloc(n* sizeof(int*));

    for (int i = 0; i < n; ++i) {
        arr[i] = malloc(k * sizeof(int));
        for (int j = 0; j < k; ++j) {
            scanf("%d", *(arr + i) + j);
        }
    }

    timsort(arr, n, k, x);

    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i][i % k]);
    }
    free(arr);
    // for (int i = 0; i < n; ++i) {
    //     for (int j = 0; j < k; ++j) {
    //         printf("%d ", arr[i][j]);
    //     }
    //     printf("\n");
    // }
    return 0;
}