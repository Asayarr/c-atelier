#include <stdio.h>
int main(){
    int n, N;
    scanf("%d", &n);
    int a[n + 5];
    for (int i = 0; i < n; ++i){
        scanf("%d", &a[i]);
    }
    scanf("%d", &N);
    int k = N % n;
    for (int i = 0; i < n; ++i){
        int idx = (i - k + n) % n;
        printf("%d ", a[idx]);
    }
    printf("\n");
    return 0;
}