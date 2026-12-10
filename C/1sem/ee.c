#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

long long iabs(long long x){ return (x < 0) ? -x : x;}


void ee(long long int x, long long int y) {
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
  printf("%lld %lld %lld", vold * sign_x, uold * sign_y, y);
}

int main() {
  long long x = 0, y = 0, g;
  int res;
  
  res = scanf("%lli %lli", &x, &y);
  assert(res == 2);
  ee(x, y);
  return 0;
}