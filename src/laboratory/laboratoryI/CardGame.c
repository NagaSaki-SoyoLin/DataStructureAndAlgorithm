//线性结构：纸牌游戏
#include <stdio.h>
#include <stdlib.h>
// #include <tgmath.h>

typedef int ElemType;

typedef struct {
    ElemType *elem; // 空间基地址，空间存放纸牌正反面状态值,正/反分别用1/0表示
    int length; // 存放纸牌数
    int listsize; // 存放空间的容量
} SqList;

void InitSqList(SqList *L, int len) {
    L->elem = (ElemType *) malloc((len + 1) * sizeof(ElemType));
    for (int i = 1; i <= len; i++) L->elem[i] = 1;
    L->length = len;
    L->listsize = len + 1;
}

int main() {
    SqList L;
    int n;
    scanf("%d", &n);
    InitSqList(&L, n);

    for (int i = 2; i <= n; i++) {
        for (int j = i; j <= n; j += i) L.elem[j] ^= 1;
    }

    //约数有几个，就翻转几次，正面反转偶数次翻回正面
    //只有完全平方数的约数是奇数个
    // int cnt = 0;
    // for (int i = 1; i <= n; i++) {
    //     int m = (int)sqrt(i);
    //     if (m * m == i) {
    //         printf("%d ", i);
    //         cnt++;
    //     }
    // }
    // printf("\n%d", cnt);

    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        if (L.elem[i] == 1) {
            printf("%d ", i);
            cnt++;
        }
    }
    printf("\n%d", cnt);

    return 0;
}
