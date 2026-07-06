// 辅助循环队列

#ifndef HITSZDATASTRUCTUREALGORITHM_QUEUE_H
#define HITSZDATASTRUCTUREALGORITHM_QUEUE_H

#define MAXQSIZE 100 // 最大队列长度
#ifdef QElemType
#endif
#include <stdlib.h>

typedef struct {
    QElemType *base; // 初始化的动态分配存储空间
    int front; // 头指针，若队列不空，指向队列头元素
    int rear; // 尾指针，若队列不空，指向队列尾元素的下一个位置
} Queue;

// 队列初始化算法
inline int InitQueue(Queue *Q) {
    // 构造一个空队列Q
    Q->base = (QElemType *) malloc(MAXQSIZE * sizeof(QElemType));
    if (!Q->base) return 0; // 存储分配失败
    Q->front = Q->rear = 0;
    return 1;
}

// 入队列算法
inline int EnQueue(Queue *Q, QElemType e) {
    // 插入元素e为Q的新的队尾元素
    if ((Q->rear + 1) % MAXQSIZE == Q->front) return 0; // 队列满
    Q->base[Q->rear] = e;
    Q->rear = (Q->rear + 1) % MAXQSIZE;
    return 1;
}

// 出队列算法
inline int DeQueue(Queue *Q, QElemType *e) {
    // 若队列不空，则删除Q的队头元素，用e返回其值，并返回1；否则返回0
    if (Q->front == Q->rear) return 0;
    *e = Q->base[Q->front];
    Q->front = (Q->front + 1) % MAXQSIZE;
    return 1;
}

// 求队列长度的算法
inline int QueueLength(Queue Q) {
    return (Q.rear - Q.front + MAXQSIZE) % MAXQSIZE;
}

// 队列判空
inline int QueueEmpty(Queue Q) {
    return Q.front == Q.rear;
}

#endif //HITSZDATASTRUCTUREALGORITHM_QUEUE_H
