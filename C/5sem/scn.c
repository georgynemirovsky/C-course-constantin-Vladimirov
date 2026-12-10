#include <stdio.h>
#include <string.h>

int main() {
    int sum = 0;
    char a;

    while (scanf("%c", &a) == 1) {
        sum += a;
    }
    printf("%d", sum);
    return 0;
}