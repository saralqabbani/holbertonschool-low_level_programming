#include <stdio.h>

int main(void)
{
    int x = 10;
    int y = 30;
    int *p = &x;
    int *q = p;

    *q = 20;
    printf("x = %d\n", x);

    q = &y;
    *q = 40;

    printf("x = %d, y = %d\n", x, y);
    printf("*p = %d, *q = %d\n", *p, *q);

    return 0;
}
