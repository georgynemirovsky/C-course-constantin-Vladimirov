#include <stdio.h>
#include <assert.h>

void factorial_convert(unsigned int x)
{
    unsigned int counter = 2;
    unsigned int converted_arr[32] = {0};
    while (x > 0)
    {
        unsigned int tmp = x % counter;
        x /= counter;
        converted_arr[counter - 2] = tmp;
        counter += 1;
    }

    for (int i = counter - 3; i >= 0; --i)
    {
        printf("%u.", converted_arr[i]);
    }
    
    printf("\n");
}
int main(int argc, char* argv[])
{
    unsigned int x, res;
    res = scanf("%u", &x);
    assert(res == 1);

    factorial_convert(x);

    return 0;
}