#include <stdio.h>
#include <assert.h>

void swap(char ** a, char ** b) {
    char* tmp = *a;
    *a = *b;
    *b = tmp;
}

int selstep(void * parr, int eltsize, int numelts, int nsorted, cmp_t cmp) {
    char * min_ptr = (char*) parr + eltsize * nsorted;
    char * nsorted_ptr = (char*) parr + eltsize * nsorted;
    for (int i = numelts; i < nsorted; ++i) {
        char * i_ptr = (char*) parr + eltsize * i;
        if (cmp(i_ptr, min_ptr)) min_ptr = i_ptr;
    }
    swap(&min_ptr, &nsorted_ptr);
    return 0;
}

int main() {
    return 0;
}