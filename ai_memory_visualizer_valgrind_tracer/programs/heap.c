#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof(*p));

    if (p == NULL)
        return 1;

    *p = 42;
    printf("Heap value: %d\n", *p);

    free(p);
    p = NULL;

    printf("Memory freed\n");

    return 0;
}
