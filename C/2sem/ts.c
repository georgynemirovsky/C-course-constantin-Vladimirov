#include <stdio.h>
#include <assert.h>

struct point_t {
    int x, y;
};
struct triangle_t {
    struct point_t pts[3];
};

int double_area(struct triangle_t tr);

int main(int argc, char* argv[]) {
    struct triangle_t abc;
    for (int i = 0; i < 3; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        abc.pts[i].x = x;
        abc.pts[i].y = y;
    }

    int s = double_area(abc);
    printf("%d", s);
    return 0;
}

int iabs(int x) {
    return (x < 0) ? -x : x;
}
int double_area(struct triangle_t tr) {
    struct point_t a = tr.pts[0], b = tr.pts[1], c = tr.pts[2];
    int res = iabs(b.x * c.y - b.y * c.x - (a.x * c.y - a.y * c.x) + a.x * b.y - a.y * b.x);
    return res;
}