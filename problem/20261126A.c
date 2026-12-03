#include <stdio.h>

int is_prime(int x){
    if (x < 2){
        return 0;
    }
    for (int d = 2; d * d <= x; ++d){
        if(x % d == 0){
            return 0;
        }
    }
    return 1;
}

int main()
{
    int n;
    scanf("%d", &n);

    int count = 0;

    for (int i = 2; i < n; i++)
    {
        if (is_prime(i))
        {
            if (count > 0)
            {
                if (count % 10 == 0)
                {
                    printf("\n");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("%d", i);
            count++;
        }
    }

    printf("\n");
    return 0;
}