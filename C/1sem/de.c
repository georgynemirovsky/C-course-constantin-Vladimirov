#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

long long iabs(long long x){ return (x < 0) ? -x : x;}


void de(long long int x, long long int y, long long c) {
  long long int r = 0, q = 0;
  long long uold = 1, u = 0, vold = 0, v = 1;
  int sign_x = x / iabs(x), sign_y = y / iabs(y);
  x = iabs(x);
  y = iabs(y);
	while (x != 0) {
		r = y%x;
    q = y/x;
    y = x;
    x = r;
    long long utmp = u;
    long long vtmp = v;
    u = uold - q * u;
    v = vold - q* v;
    uold = utmp;
    vold = vtmp;
	}
  if (c % y != 0) {
    printf("NONE");
    return;
  }
  printf("%lld %lld", (c / y)* vold * sign_x, (c / y) * uold * sign_y);
}

int main() {
  long long a = 0, b = 0, c = 0;
  int res;
  
  res = scanf("%lli %lli %lli", &a, &b, &c);
  assert(res == 3);
  de(a, b, c);
  return 0;
}