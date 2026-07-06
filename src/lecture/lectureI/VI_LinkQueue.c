// 链队列
#include <stdlib.h>
typedef int TreeNode;

typedef struct QNode {
    // 结点类型
    TreeNode data;
    struct QNode *next;
} QNode, *QueuePtr;

typedef struct {
    // 链队列类型
    QueuePtr front; // 队头指针
    QueuePtr rear; // 队尾指针
} LinkQueue;

// 带头结点的链队列初始化
int InitQueue(LinkQueue *Q) {
    Q->front = Q->rear = (QueuePtr) malloc(sizeof(QNode));
    if (!Q->front) return 0; // 存储分配失败
    Q->front->next = NULL;
    return 1;
}

// 带头结点的链队列入队算法
int EnQueue(LinkQueue *Q, TreeNode e) {
    // 插入元素e为Q的新的队尾元素
    QueuePtr p = (QueuePtr) malloc(sizeof(QNode));
    if (!p) return 0; // 存储分配失败
    p->data = e;
    p->next = NULL;
    Q->rear->next = p; // 原来的尾结点的next域指向新的结点p
    Q->rear = p; // rear移动到新的结点p
    return 1;
}

// 带头结点的链队列出队算法
int DeQueue(LinkQueue *Q, TreeNode *e) {
    // 若队列不空，则删除Q的队头元素，用e返回其值，并返回1；否则返回0
    if (Q->front == Q->rear) return 0;
    QueuePtr p = Q->front->next;
    *e = p->data;
    Q->front->next = p->next;
    // 注意当只有一个结点时，记得队尾指针要指向队头
    if (Q->rear == p) Q->rear = Q->front;
    free(p);
    return 1;
}
