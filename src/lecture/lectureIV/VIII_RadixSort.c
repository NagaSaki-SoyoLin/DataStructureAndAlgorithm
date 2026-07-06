// 基数排序——稳定
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef int records;

// 链式基数排序存储结构
typedef struct celltype {
    records element;
    struct celltype *next;
} celltype; // 结点类型
struct QUEUE {
    celltype *front; // 指向链表头结点
    celltype *rear; // 指向链表最后一个结点
}; // 队列定义

// 置空队列
void MAKENULL(struct QUEUE *Q) {
    Q->front = NULL;
    Q->rear = NULL;
}

// 取队头元素
records FRONT(const struct QUEUE *Q) {
    return Q->front->element;
}

// 删除队头元素
void DEQUEUE(struct QUEUE *Q) {
    celltype *p = Q->front;
    Q->front = Q->front->next;
    if (Q->front == NULL) Q->rear = NULL;
    free(p);
}

// 判断队列是否为空
int EMPTY(const struct QUEUE *Q) {
    return Q->front == NULL;
}

// 入队
void ENQUEUE(records data, struct QUEUE *Q) {
    celltype *newNode = (celltype *) malloc(sizeof(celltype));
    newNode->element = data;
    newNode->next = NULL;
    if (Q->front == NULL) Q->front = newNode;
    else Q->rear->next = newNode;
    Q->rear = newNode;
}

// 取位数值
int RADIX(int k, int pass) {
    return k / (int) pow(10, pass - 1) % 10;
}

// 链式收集算法
void CONCATENATE(struct QUEUE *Q0, const struct QUEUE *Q1) {
    if (!EMPTY(Q1)) {
        if (EMPTY(Q0)) Q0->front = Q1->front;
        else Q0->rear->next = Q1->front;
        Q0->rear = Q1->rear;
        // 把Q0的最后一个节点指向Q1的第一个结点；修改Q0的尾指针
    }
}

void RadixSort(int figure, struct QUEUE *A) {
    struct QUEUE Q[10];
    // pass用于位数循环，r取位数
    for (int pass = 1; pass <= figure; pass++) {
        for (int i = 0; i <= 9; i++) MAKENULL(&Q[i]); // 置空队列
        while (!EMPTY(A)) {
            records data = FRONT(A); // 取队头元素
            DEQUEUE(A); // 删除队头元素
            int r = RADIX(data, pass); // 取位数值
            ENQUEUE(data, &Q[r]); // 入队
        }

        // // 顺序收集算法
        // for (i = 0; i <= 9; i++)
        //     while (!EMPTY(&Q[i])) {
        //         records data = FRONT(&Q[i]);
        //         DEQUEUE(&Q[i]);
        //         ENQUEUE(data, A);
        //     } //顺序需要入队和出队操作
        for (int i = 1; i <= 9; i++) CONCATENATE(&Q[0], &Q[i]);
        *A = Q[0]; // 链式只需要修改指针就可以了；把所有的关键字都收集到Q[0]中
    }
}
