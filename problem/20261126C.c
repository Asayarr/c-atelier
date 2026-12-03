#include <stdio.h>

int main()
{
    int n;
    scanf("%d", &n);

    int num;
    scanf("%d", &num);

    int max_val = num;
    int min_val = num;

    for (int i = 1; i < n; i++)
    {
        scanf("%d", &num);

        if (num > max_val)
        {
            max_val = num;
        }
        if (num < min_val)
        {
            min_val = num;
        }
    }

    printf("%d\n", max_val - min_val);

    return 0;
}