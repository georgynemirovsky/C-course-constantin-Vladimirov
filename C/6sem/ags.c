int caller(int a, int b, int n)
{
    int prod = 1;
    int mult = a % n;
    while (b > 0){
        if (b%2 == 1){
            prod = (prod * mult) % n;
            b--;
        }
        mult = (mult * mult) % n;
        b /= 2;
    }
    return prod;
}