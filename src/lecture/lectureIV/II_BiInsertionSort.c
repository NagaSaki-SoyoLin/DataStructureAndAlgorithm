// 折半插入排序算法——稳定
#include "XI_SortStruct.h"

void BiInsertionSort(SqList *L) {
    for (int i = 2; i <= L->length; ++i) {
        L->r[0] = L->r[i]; // 将L->r[i]暂存到L->r[0]
        int low = 1, high = i - 1; // 查找区间
        while (low <= high) {
            int m = (low + high) / 2; // 折半
            if (L->r[0].key <= L->r[m].key)
                high = m - 1; // 插入点在低半区
            else
                low = m + 1; // 插入点在高半区
        }
        for (int j = i - 1; j >= high + 1; --j) // 插入位置为high+1
            L->r[j + 1] = L->r[j]; // 记录后移
        L->r[high + 1] = L->r[0]; // 插入
    }
}
