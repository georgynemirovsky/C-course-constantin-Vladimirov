#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct matrix_t {
    double ** data;
    int size;
};

void print_mat(struct matrix_t* matrix) {
    int size = matrix->size;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            printf("%.2lf ", matrix->data[i][j]);
        }
        printf("\n");
    }
    printf("---------\n");
}

double find_max(struct matrix_t* matrix, int current, int* max_i, int* max_j){
    double max = fabs(matrix->data[current][current]);
    for (int i = current; i < matrix->size; i++) {
        for (int j = current; j < matrix->size; j++) {
            if (fabs(matrix->data[i][j]) >= max) {
                max = fabs(matrix->data[i][j]);
                *max_i = i;
                *max_j = j;
            }
        }
    }

    // printf("%lf %d %d \n", max, *max_i, *max_j);
    return max;
}

void swap_rows(struct matrix_t* matrix, int i, int j) {
    double *tmp = matrix->data[i];
    matrix->data[i] = matrix->data[j];
    matrix->data[j] = tmp;
}

void swap(double* a, double* b) {
    double tmp = *a;
    *a = *b;
    *b = tmp;
}

void swap_columns(struct matrix_t* matrix, int i, int j) {
    for (int k = 0; k < matrix->size; ++k) {
        swap(*(matrix->data + k) + i, *(matrix->data + k) + j);
    }
}

struct matrix_t* init_mat() {
    int size;
    scanf("%d", &size);
    struct matrix_t* matrix = calloc(1, sizeof(struct matrix_t));
    matrix->size = size;

    matrix->data = malloc(size * sizeof(double*));
    for (int i = 0; i < size; ++i) {
        matrix->data[i] = malloc(size * sizeof(double));
        for (int j = 0; j < size; j++) {
            scanf("%lf", *(matrix->data + i) + j);
        }
    }
    return matrix;
}

struct matrix_t* init_test_mat() {
    int size;
    scanf("%d", &size);

    struct matrix_t* matrix = calloc(1, sizeof(struct matrix_t));

    double idx = 1.0;
    matrix->size = size;
    matrix->data = malloc(size * sizeof(double*));
    for (int i = 0; i < size; ++i) {
        matrix->data[i] = malloc(size * sizeof(double));
        for (int j = 0; j < size; j++) {
            matrix->data[i][j] = idx;
            idx++;
        }
    }
    return matrix;
}

void add_scaled_row(struct matrix_t* matrix, int res_row, int src_row, double alpha) {
    for (int i = 0; i < matrix->size; ++i) {
        matrix->data[res_row][i] += matrix->data[src_row][i] * alpha;
    }
}

void delete_mat(struct matrix_t* matrix) {
    for (int i = 0; i < matrix->size; ++i) {
        free(matrix->data[i]);
        matrix->data[i] = NULL;
    }
    free(matrix->data);
    matrix->data = NULL;
    free(matrix);
}

int to_upper_triangular(struct matrix_t *m) {
    int i_max = 0, j_max = 0;
    int perm = 0;
    for (int i = 0; i < m->size; ++i) {
        double max = find_max(m, i, &i_max, &j_max);
        if (max == 0) return -1;
        if (i_max != i) {perm++; swap_rows(m, i_max, i);}
        if (j_max != i) {perm++; swap_columns(m, j_max, i);}

        for (int j = i + 1; j < m->size; ++j) {

            double alpha = -m->data[j][i] / m->data[i][i];
            // printf("%lf \n", alpha);
            add_scaled_row(m, j, i, alpha);
        }
    }
    return perm;
}

double determenate(struct matrix_t* matrix) {
    int perm = to_upper_triangular(matrix);

    if (perm == -1) return 0;
    double res = 1;
    for (int i = 0; i < matrix->size; ++i) {
        res *= matrix->data[i][i];
    }

    return ((perm & 1) == 0) ? res : -res;
}

int main() {
    struct matrix_t* mat = NULL;

    mat = init_mat();

    printf("%d \n", (int)round(determenate(mat)));
    //print_mat(mat);
    delete_mat(mat);
    return 0;
}