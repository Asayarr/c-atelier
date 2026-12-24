#include <stdio.h>
int main(){
    int a[15];
    int sum = 0;
    float avg;
    for (int i = 0; i < 10; ++i)
    {
        scanf("%d", &a[i]);
        sum += a[i];
    }
    avg = sum / 10.0;
    printf("%.1f\n", avg);
    for (int i = 0; i < 10; ++i){
        if(a[i] > avg){
            printf("%d ", a[i]);
        }
    }
    printf("\n");
    return 0;
}