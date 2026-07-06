// 希尔排序算法——不稳定
#include  "XI_SortStruct.h"

void ShellSort(SqList *L, int dlta[], int t) {
    // dlta[]为增量序列，t为dlta[]的个数
    for (int k = 0; k < t; ++k) {
        // 一趟增量为dlta[k]的插入排序
        for (int i = dlta[k] + 1; i <= L->length; ++i) {
            // 从每个子序列第二个元素开始
            if (L->r[i].key < L->r[i - dlta[k]].key) {
                // 将L.r[i]插入到间隔为dk的子序列中合适的位置
                L->r[0] = L->r[i]; // 暂存在R[0]
                int j;
                for (j = i - dlta[k]; j > 0 && L->r[0].key < L->r[j].key; j -= dlta[k]) {
                    L->r[j + dlta[k]] = L->r[j]; // 记录后移，查找插入位置
                }
                L->r[j + dlta[k]] = L->r[0]; // 插入
            }
        }
    }
}
