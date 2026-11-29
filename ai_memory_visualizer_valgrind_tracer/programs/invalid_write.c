#include <stdlib.h>

int main(void)
{
    int *p = malloc(2 * sizeof(*p));

    if (p == NULL)
        return 1;

    p[0] = 10;
    p[1] = 20;
    p[2] = 30;

    free(p);

    return 0;
}
