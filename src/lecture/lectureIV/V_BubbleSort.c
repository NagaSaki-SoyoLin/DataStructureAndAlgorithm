// 起泡（冒泡）排序算法——稳定
#include "XI_SortStruct.h"

void BubbleSort(SqList *L) {
    for (int i = 1; i <= L->length - 1; i++) {
        // 目前有i-1个元素已经“沉底”
        int noSwap = 1;
        for (int j = 1; j <= L->length - i; j++) {
            if (L->r[j].key > L->r[j + 1].key) {
                RcdType temp = L->r[j];
                L->r[j] = L->r[j + 1];
                L->r[j + 1] = temp;
                noSwap = 0;
            }
            if (noSwap) break; // 两两都不用互换，说明已经排好序了
        }
    }
}
