#include <stdio.h>

void TenToTwo(int x)
{
    if (x == 0)
    {
        printf("0\n");
        return;
    }

    int arr[32];
    int i = 0;

    while (x > 0)
    {
        arr[i] = x % 2;
        x /= 2;
        i++;
    }

    for (int j = i - 1; j >= 0; j--)
    {
        printf("%d", arr[j]);
    }
    printf("\n");
}

int main()
{
    int x;
    scanf("%d", &x);
    TenToTwo(x);
    return 0;
}