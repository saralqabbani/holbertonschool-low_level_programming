#include <stdio.h>

void recursive(int n)
{
    printf("Enter: %d\n", n);

    if (n > 0)
        recursive(n - 1);

    printf("Exit: %d\n", n);
}

int main(void)
{
    recursive(3);
    return 0;
}
