#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

long long gcd(long long x, 
                       long long y) {
  long long int r = 0, q = 0;
  x = (x > 0) ? x:(-x);
  y = (y > 0) ? y:(-y);
	while (y != 0) {
		r = x%y;
    q = x/y;
    printf("%d ", q);
    x = y;
    y = r;
	}
  return x;
}

int main() {
  long long x = 0, y = 0, g;
  int res;
  
  res = scanf("%lli %lli", &x, &y);
  assert(res == 2);
  g = gcd(x, y);

  
  // printf("%lli\n", g);
  return 0;
}