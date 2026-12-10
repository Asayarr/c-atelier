#include <stdio.h>

void fun(int n){
    if (n == 1)
        return;

    if (n % 2 != 0){
        n = n * 3 + 1;
    }
    else{
        n /= 2;
    }
    printf("%d ", n);
    fun(n);
}

int main(){
    int n;
    scanf("%d", &n);

    fun(n);
    printf("End\n");

    return 0;
}