//4003 验证回文串
#include <stdio.h>
#include <string.h>
#define MaxSize 100

int main(void) {
    char a[MaxSize], str[MaxSize];
    scanf("%s", a);

    for (int i = 0, j = 0; i < strlen(a); i++) {
        if ((a[i] < 'a' || a[i] > 'z') && (a[i] < 'A' || a[i] > 'Z')) continue;
        str[j++] = a[i];
    }

    int n = (int) strlen(str), flag = 1;
    for (int i = 0; i < n / 2; i++) {
        int tmp = str[i] - str[n - 1 - i];
        if (tmp != 0 && tmp != 'a' - 'A' && tmp != 'A' - 'a') {
            flag = 0;
            break;
        }
    }

    if (flag == 1) printf("true");
    else printf("false");

    return 0;
}
