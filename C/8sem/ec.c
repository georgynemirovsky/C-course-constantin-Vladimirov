#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double f(double x, double a, double b, double c) {
    return a * x * x * sin(x) + b * x * cos(x) + c;
}


int dichotomy(double a, double b, double c, double N, double accuracy) {
    if (a == 0 && b == 0 && c == 0) return 0;
    double l = -N, r = N, m = 0.0, lval, rval;
    double mval = f(m, a, b, c);

    int steps = 0;
    if (f(N, a, b, c) * f(-N, a, b, c) > 0) return 0;

    while (fabs(mval) > accuracy) {
        m = (l + r) / 2.0;
        lval = f(l, a, b, c);
        rval = f(r, a, b, c);
        mval = f(m, a, b, c);

        if (mval * lval > 0) l = m;
        else r = m;
        steps++;
    }

    return steps;
}


int ridders_method(double a, double b, double c, double N, double accuracy) {
    if (a == 0 && b == 0 && c == 0) return 0;

    double l = -N, r = N, m = 0;
    double fl = f(l, a, b, c), fr = f(r, a, b, c), fm = f(m, a, b, c);
    double xn = r, fxn = fr;

    int steps = 0;
    if (fl * fr > 0) return 0;


    while (fabs(fxn) > accuracy) {
        xn = m + (m - l) * (fm * copysign(1.0, fl)) / sqrt(fm * fm - fl * fr);
        fxn = f(xn, a, b, c);
        if (fxn * fl < 0) {r = xn; fr = fxn;}
        else {l = xn; fl = fxn;}
        m = (l + r) / 2.0;
        fm = f(m, a, b, c);
        steps++;
    }

    return steps;
}

int main() {
    double a, b, c, N, accuracy;
    scanf("%lf %lf %lf %lf %lf", &a, &b, &c, &N, &accuracy);

    printf("%d %d", dichotomy(a, b, c, N, accuracy), ridders_method(a, b, c, N, accuracy));
    return 0;
}