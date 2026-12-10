#include <stdio.h>

int is_prime(int x){
    if (x < 2)
    {
        return 0;
    }
    for (int d = 2; d * d <= x; ++d)
    {
        if (x % d == 0)
        {
            return 0;
        }
    }
    return 1;
}

int is_palindrome(int x){
    int o = x;
    int r = 0;
    while (x > 0){
        r *= 10;
        r += x % 10;
        x /= 10;
    }


    if(o == r){
        return 1;
    }
    return 0;
}

int main(){
    int n;
    while (scanf("%d", &n) != EOF){
        int cnt = 0;
        for (int x = 11; x <= n; ++x)
        {
            if (is_prime(x) && is_palindrome(x))
            {
                cnt += 1;
            }
        }

        printf("%d\n", cnt);
    }

    return 0;
}