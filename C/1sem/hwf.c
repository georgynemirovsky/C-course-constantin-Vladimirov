#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int next_turn(int total, int possible);

int main()
{
    int n, q, res;

    res = scanf("%d%d", &n, &q);
    assert(res == 2);

    n = next_turn(n, q);
    printf("%d\n", n);

    return 0;
}

int next_turn(int total, int possible) {
    int prev = 1;
    long last = 1;

    int last_fib = 1;
    while (last + prev <= total){
        int tmp = last;
        last += prev;
        prev = tmp;
        last_fib++;
    }

    int last_rank = last;
    if (total - last == 0) {
        return 1;
    }

    int flag_NAF = 0;
    for (int i = last_fib; i > 0; --i){
        if (total - last >= 0 && flag_NAF == 0){
            total -= last;
            flag_NAF = 1;
            last_rank = last;
        } else {
            flag_NAF = 0;
        }
        prev = last - prev;
        last = last - prev;
    }

    if (last_rank > possible) return 1;
    return last_rank;
}