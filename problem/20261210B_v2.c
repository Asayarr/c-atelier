#include <stdio.h>

void TenToTwo(int x){
    if(x > 1){
        TenToTwo(x / 2);
    }
    printf("%d", x % 2);
}

int main(){
    int n;
    scanf("%d", &n);
    TenToTwo(n);
    printf("\n");
    return 0;
}