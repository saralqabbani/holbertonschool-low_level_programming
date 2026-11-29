#include <stdio.h>

void update(int *p)
{
    int y = 20;
    *p = y;
}

int main(void)
{
    int x = 10;

    printf("Before: %d\n", x);
    update(&x);
    printf("After: %d\n", x);

    return 0;
}
