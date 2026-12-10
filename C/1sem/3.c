#include <stdio.h>
#include <assert.h>

void convert(unsigned int x, unsigned int y)
{
    unsigned int counter = 0;
    unsigned int converted_arr[32];
    while (x > 0)
    {
        unsigned int tmp = x%y;
        x /= y;
        converted_arr[counter] = tmp;
        counter += 1;
    }

    for (int i = counter - 1; i >= 0; --i)
    {
        printf("%d", converted_arr[i]);
    }
    
    printf("\n");
}
int main(int argc, char* argv[])
{
    unsigned int x, y, res;
    res = scanf("%u%u", &x, &y);
    assert(res == 2);

    convert(x, y);

    return 0;
}