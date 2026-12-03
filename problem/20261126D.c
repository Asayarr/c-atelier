#include <stdio.h>

void factorize(int x)
{
    printf("%d=", x);

    int temp = x;

    int first = 1;
    int d = 2;
    while (d * d <= temp){
        if (temp % d == 0){
            while (temp % d == 0)
            {
                if (!first)
                {
                    printf("*");
                }
                first = 0;
                printf("%d", d);
                temp /= d;
            }
        }
        d++;
    }

    if(temp > 1)
    {
        if (!first)
        {
            printf("*");
        }
        printf("%d", temp);
    }

    printf("\n");
}

int main()
{
    int a, b;
    scanf("%d %d", &a, &b);

    for (int x = a; x <= b; ++x)
    {
        factorize(x);
    }

    return 0;
}
