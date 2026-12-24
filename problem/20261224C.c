#include <stdio.h>
#include <string.h>

int main(){
    int n;
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; ++i)
    {
        char s[100];
        gets(s);
        int len = strlen(s);
        for (int j = 0; j < len; j++)
        {
            if(s[j] >= 'a' && s[j] <= 'z'){
                s[j] = (s[j] - 'a' + 1) % 26 + 'a';
            }
            else if (s[j] >= 'A' && s[j] <= 'Z'){
                s[j] = (s[j] - 'A' + 1) % 26 + 'A';
            }
        }
        puts(s);
    }
    return 0;
}