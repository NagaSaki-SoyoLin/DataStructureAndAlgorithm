// 树形选择排序（竞标赛排序）——稳定
// 堆排序——不稳定
#include "XI_SortStruct.h"
typedef SqList HeapType;

// 从堆顶到叶子的调整过程称为“筛选”，筛选算法
void HeapAdjust(HeapType *H, int s, int m) {
    // 已知H.r[s…m]中的记录关键字除H.r[s].key之外均满足堆的定义
    // 本函数调整H.r[s]的关键字，使得H.r[s…m]成为大根堆
    RcdType rc = H->r[s];
    for (int j = 2 * s; j <= m; j *= 2) {
        // 沿key较大的孩子结点向下筛选
        if (j < m && H->r[j].key < H->r[j + 1].key) {
            ++j; // j为key较大的记录的下标
        }
        if (rc.key >= H->r[j].key) break;
        H->r[s] = H->r[j];;
        s = j;
    }
    H->r[s] = rc; // rc应插入在位置s上
}

void HeapSort(HeapType *H) {
    // 假设此时已经根据序列值建好完全二叉树
    // 其实不需任何操作，就是按照层次遍历次序将排序序列看成一个完全的二叉树
    for (int i = H->length / 2; i > 0; --i) {
        // 第一步：从最后一个非终端结点（非叶子结点）开始建堆
        HeapAdjust(H, i, H->length);
    }
    for (int i = H->length; i > 1; --i) {
        // 第二步：在输出堆顶元素之后，调整剩余元素成为一个新的堆
        RcdType temp = H->r[i];
        H->r[i] = H->r[1];
        H->r[1] = temp; // 将堆顶记录和子序列最后一个记录交换
        HeapAdjust(H, 1, i - 1); // 重新调整为大根堆
    }
}
