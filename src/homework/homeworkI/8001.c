//8001 反转字符串
#include <stdio.h>
#include <string.h>
#define MaxSize 100

void reverse(char str[], int l, int r) {
    while (l < r) {
        char tmp = str[l];
        str[l] = str[r];
        str[r] = tmp;
        l++, r--;
    }
}

int main(void) {
    char str[MaxSize];
    int k;
    scanf("%s", str);
    scanf("%d", &k);

    int len = (int) strlen(str);
    for (int i = 0; i < len; i += k * 2) {
        int l = i, r = i + k - 1;
        if (r >= len) r = len - 1;
        reverse(str, l, r);
    }

    printf("%s\n", str);
    return 0;
}
