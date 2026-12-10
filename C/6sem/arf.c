#include <math.h>

int foo(int a) {
	double x = (double)a;
	return round(x * (log(x) + log(log(x))));
}