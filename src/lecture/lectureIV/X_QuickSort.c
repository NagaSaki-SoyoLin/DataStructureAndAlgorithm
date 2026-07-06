// 快速排序——不稳定（采用分治的思想）
#include "XI_SortStruct.h"

void QuickSort(SqList *A, int i, int j) {
    if (i >= j) return; // 递归终止条件
    // 划分：以A[i]为基准，将数组分为两部分
    int x = A->r[i].key;
    int low = i, high = j;
    while (low < high) {
        while (low < high && A->r[high].key >= x) high--;
        while (low < high && A->r[low].key < x) low++;
        if (low < high) {
            RcdType temp = A->r[low];
            A->r[low] = A->r[high];
            A->r[high] = temp;
        }
    }
    int k = high; // 基准元素最终位置
    QuickSort(A, i, k); // 递归排序左子区间
    QuickSort(A, k + 1, j); // 递归排序右子区间
}
