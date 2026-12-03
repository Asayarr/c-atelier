#include <stdio.h>

void reverse(char c){
    if (c >= 'a' && c <= 'z'){
        c -= 32;
    }
    else if (c >= 'A' && c <= 'Z'){
        c += 32;
    }
    printf("%c", c);
}

int main(){
    char ch;
    while ((ch = getchar()) != '\n' && ch != EOF){
        reverse(ch);
    }
    printf("\n");
    return 0;
}