// 串的堆式存储结构
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *ch; // 若非空，按长度分配，否则为NULL
    int length; // 串的长度
} HString;

// 串的联结操作
int StrConcat(HString *T, const HString *s1, const HString *s2) {
    // 用T返回由s1和s2联结而成的串
    if (T->ch) free(T->ch); // 释放旧空间
    T->length = s1->length + s2->length;
    if ((T->ch = (char *) malloc(T->length * sizeof(char))) == NULL) {
        printf("系统空间不够,申请空间失败!\n");
        return 0;
    }
    for (int i = 0; i < s1->length; i++) {
        T->ch[i] = s1->ch[i]; // 将串s复制到串T中
    }
    for (int i = 0, j = s1->length; i < s2->length; i++, j++) {
        T->ch[j] = s2->ch[i]; // 将串s2复制到串T中
    }
    free(s1->ch);
    free(s2->ch);
    return 1;
}
