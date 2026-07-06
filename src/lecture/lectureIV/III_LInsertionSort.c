// 表插入排序算法
#include <limits.h>
#include "XI_SortStruct.h"
#define SIZE 100

// 表插入排序的存储结构
typedef struct {
    RcdType rc; //记录项
    int next; // 指针项
} SLNode; // 表结点类型
typedef struct {
    SLNode r[SIZE]; // 0号单元为表头结点
    int length; // 链表当前长度
} SLinkListType;

void LInsertionSort(SLinkListType *SL) {
    // 对记录序列SL[1..n]作表插入排序
    SL->r[0].rc.key = INT_MAX;
    SL->r[0].next = 1;
    SL->r[1].next = 0;
    // 头结点的下标为0，初始化静态链表：使第一个结点和头结点构成循环的链表
    for (int i = 2; i <= SL->length; ++i) {
        // i指示要处理的位置
        int j, k;
        for (j = 0, k = SL->r[0].next; SL->r[k].rc.key <= SL->r[i].rc.key;) {
            // 查找插入位置
            j = k;
            k = SL->r[k].next; // 利用j记录k的前驱结点
        }
        SL->r[j].next = i;
        SL->r[i].next = k; // 结点i插入在结点j和结点k之间
    }
}

// 根据建好的链表重新排列元素，使得物理有序
void Arrange(SLinkListType *SL) {
    int p = SL->r[0].next; // p指示第一个记录的当前位置
    for (int i = 1; i < SL->length; ++i) {
        // SL.r[1..i-1]已经按照关键字排列
        while (p < i) p = SL->r[p].next;
        // 找到真正的第i个记录：如果p<i，意味着p位置的数据已经被移走了
        int q = SL->r[p].next; // q指示第i+1个记录所在的位置
        if (p != i) {
            // 如果p与i相等，则表明已在正确的位置上，那就不需要调整了
            SLNode temp = SL->r[p];
            SL->r[p] = SL->r[i];
            SL->r[i] = temp; // 交换记录，使第i个记录到位
            SL->r[i].next = p; // 指向被移走的记录，以便通过while找到正确的值
        }
        p = q; // 为找第i+1个记录作准备
    }
}
