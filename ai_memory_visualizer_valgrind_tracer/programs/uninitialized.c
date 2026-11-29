#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof(*p));

    if (p == NULL)
        return 1;

    if (*p == 10)
        printf("Equal\n");
    else
        printf("Not equal\n");

    free(p);

    return 0;
}
