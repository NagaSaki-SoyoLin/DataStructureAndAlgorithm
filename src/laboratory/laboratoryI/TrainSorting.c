//线性结构：火车排序
#include <stdio.h>
#include <limits.h>
#define MaxSize 100

typedef struct {
    int data[MaxSize];
    int top;
} Stack;

typedef struct {
    int data[MaxSize];
    int front, rear;
} Queue;

void InitStack(Stack *S) {
    S->top = -1;
}

int StackEmpty(Stack S) {
    return S.top == -1;
}

int PushStack(Stack *S, int x) {
    if (S->top == MaxSize - 1) return 0;
    S->data[++S->top] = x;
    return 1;
}

int PopStack(Stack *S, int *x) {
    if (StackEmpty(*S)) return 0;
    *x = S->data[S->top--];
    return 1;
}

int StackTop(Stack S) {
    if (StackEmpty(S)) return INT_MAX;
    return S.data[S.top];
}

void InitQueue(Queue *Q) {
    Q->front = Q->rear = 0;
}

int QueueEmpty(Queue Q) {
    return Q.front == Q.rear;
}

int EnQueue(Queue *Q, int x) {
    if ((Q->rear + 1) % MaxSize == Q->front) return 0;
    Q->data[Q->rear] = x;
    Q->rear = (Q->rear + 1) % MaxSize;
    return 1;
}

int DeQueue(Queue *Q, int *x) {
    if (QueueEmpty(*Q)) return 0;
    *x = Q->data[Q->front];
    Q->front = (Q->front + 1) % MaxSize;
    return 1;
}

int main() {
    Stack s1, s2;
    InitStack(&s1);
    InitStack(&s2);

    int train;
    do {
        scanf("%d", &train);
        PushStack(&s1, train);
    } while (getchar() != '\n');
    do {
        scanf("%d", &train);
        PushStack(&s2, train);
    } while (getchar() != '\n');

    Queue q;
    InitQueue(&q);

    while (!StackEmpty(s1) || !StackEmpty(s2)) {
        int top1 = StackTop(s1), top2 = StackTop(s2);
        if (top1 < top2) PopStack(&s1, &train);
        else PopStack(&s2, &train);
        EnQueue(&q, train);
    }

    while (!QueueEmpty(q)) {
        int out;
        DeQueue(&q, &out);
        printf("%d ", out);
    }

    return 0;
}