#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double f(double x, double a, double b, double c) {
    return a * x * x * sin(x) + b * x * cos(x) + c;
}


double dichotomy(double N, double a, double b, double c) {
    if (a == 0 && b == 0 && c == 0) return 0.0;
    double l = -N, r = N, m, lval, rval, mval;

    if (f(N, a, b, c) * f(-N, a, b, c) > 0) return 0;

    while (r - l > 1e-6) {
        m = (l + r) / 2.0;
        lval = f(l, a, b, c);
        rval = f(r, a, b, c);
        mval = f(m, a, b, c);

        if (mval * lval > 0) l = m;
        else r = m;
    }

    // printf("%lf %lf \n", m, mval);
    // printf("%lf %lf \n", l, lval);
    // printf("%lf %lf \n", r, rval);

    return m;
}

int main() {
    double a, b, c, N;
    scanf("%lf %lf %lf %lf", &a, &b, &c, &N);

    double res = dichotomy(N, a, b, c);
    if (res != 0.0) printf("%.5lf", res);
    else printf("0.0");
    return 0;
}