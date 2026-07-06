// 归并排序——稳定（采用分治的思想）
#include <stdlib.h>
#include "XI_SortStruct.h"

void MergeSort(SqList *A, int i, int j) {
    if (i >= j) return;
    int k = (i + j) / 2;
    MergeSort(A, i, k);
    MergeSort(A, k + 1, j);
    SqList *B = (SqList *) malloc(sizeof(SqList)); // B为和A一样大的数组，用于临时保存排序结果
    int l = i, h = k + 1, t = i; // 设置两个指针，分别指向两个序列开头
    while (l <= k && h <= j) {
        // 注意while条件：当两个子问题都有剩余元素时
        if (A->r[l].key < A->r[h].key)
            B->r[t++] = A->r[l++];
        else
            B->r[t++] = A->r[h++];
    }
    if (l <= k) {
        for (int v = l; v <= k; v++)
            B->r[t++] = A->r[v];
    } // 第一个子问题有剩余元素
    if (h <= j) {
        for (int v = h; v <= j; v++)
            B->r[t++] = A->r[v];
    } // 第二个子问题有剩余元素
    for (int v = i; v <= j; v++)
        A->r[v] = B->r[v]; // 将归并后的数据复制到A中
    free(B);
}
