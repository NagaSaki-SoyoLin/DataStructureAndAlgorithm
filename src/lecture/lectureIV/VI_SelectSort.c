// 简单选择排序算法——不稳定
#include "XI_SortStruct.h"

void SelectSort(SqList *L) {
    for (int i = 1; i < L->length; i++) {
        // 1到i-1为有序序列
        int low = i;
        for (int j = i + 1; j <= L->length; j++) {
            if (L->r[j].key < L->r[low].key) low = j;
        }
        if (i != low) {
            L->r[0] = L->r[i];
            L->r[i] = L->r[low];
            L->r[low] = L->r[0];
        }
    }
}
