//7003 判断子串
#include <stdio.h>
#include <string.h>
#define MaxSize 100

int main(void) {
    char A[MaxSize], B[MaxSize];
    scanf("%[^\n]%*c%[^\n]", A, B);

    int flag = 0;
    for (int i = 0, j = 0; i < strlen(A); i++) {
        if (j == strlen(B) - 1) {
            flag = 1;
            break;
        }
        if (A[i] == B[j]) j++;
        else j = 0;
    }

    if (flag) printf("Yes\n");
    else printf("No\n");

    return 0;
}
