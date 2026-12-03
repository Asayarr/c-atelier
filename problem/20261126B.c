#include <stdio.h>

int main()
{
    int n;
    scanf("%d", &n);

    while (n--)
    {
        int len;
        scanf("%d", &len);

        for (int i = 1; i <= len; ++i)
        {
            for (int j = 1; j <= i; ++j)
            {
                printf("*");
            }
            printf("\n");
        }
    }

    return 0;
}