#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define EPS 0.00001

double f(double x, double a, double b, double c) {
    return a * x * x * sin(x) + b * x * cos(x) + c;
}

double df(double x, double a, double b, double c) {
    return (2 * a - b) * x * sin(x) + (a * x * x + b) * cos(x);
}

double newton(double a, double b, double c, double start) {
    double x = start, fx = f(start, a, b, c), dfx = df(start, a, b, c);
    int step = 0;

    while (fabs(fx) > EPS) {
        if (fabs(dfx) < EPS) return 0.0;
        if (step > 1e6) return 0.0;

        x -= fx / dfx;

        fx = f(x, a, b, c);
        dfx = df(x, a, b, c);
        step++;
    }
    return x;
}

int main() {
    double a, b, c, N;
    scanf("%lf %lf %lf %lf", &a, &b, &c, &N);

    double res = newton(a, b, c, N);
    if (res != 0.0) printf("%.5lf", res);
    else printf("0.0");
    return 0;
}