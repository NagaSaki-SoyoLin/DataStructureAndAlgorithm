// 直接插入排序算法——稳定
#include "XI_SortStruct.h"

void InsertionSort(SqList *L) {
    // 对顺序表L作直接插入排序
    for (int i = 2; i <= L->length; ++i) {
        if (L->r[i].key < L->r[i - 1].key) {
            L->r[0] = L->r[i]; // 复制为监视哨
            int j;
            for (j = i - 1; L->r[0].key < L->r[j].key; --j) {
                L->r[j + 1] = L->r[j]; // 记录后移
            }
            L->r[j + 1] = L->r[0]; // 插入到正确位置
        }
    }
}
