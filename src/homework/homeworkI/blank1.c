//用数组实现栈的基本操作
#include <stdlib.h>
#include <stdio.h>
#define MaxSize 40

#define PUSH 0
#define POP 1
#define GET_TOP 2
#define STACK_EMPTY 3
#define EXIT -1
#define ENQUEUE 4
#define DEQUEUE 5
#define GET_HEAD 6
#define QUEUE_EMPTY 7
#define EXIT -1

typedef int dataType;

typedef struct {
    dataType data[MaxSize];
    int top;
} Stack;

typedef struct {
    Stack *stack_in;
    Stack *stack_out;
} Queue;


void InitStack(Stack *s) {
    s->top = -1;
}

int Push(Stack *s, dataType e) {
    if (s->top == MaxSize - 1) return 0;
    s->data[++s->top] = e;
    return 1;
}

int Pop(Stack *S, dataType *e) {
    if (S->top == -1) return 0;
    *e = S->data[S->top--];
    return 1;
}

int GetTop(Stack S, dataType *e) {
    if (S.top == -1) return 0;
    *e = S.data[S.top];
    return 1;
}

int StackEmpty(Stack S) {
    return S.top == -1;
}

void StackToArray(Stack S, dataType *seq) {
    int i = 0;
    for (; i <= S.top; i++) {
        seq[i] = S.data[S.top - i];
    }
}

int StackLength(Stack S) {
    return S.top + 1;
}

void InitQueue(Queue *Q) {
    Q->stack_in = (Stack *) malloc(sizeof(Stack));
    Q->stack_out = (Stack *) malloc(sizeof(Stack));
    InitStack(Q->stack_in);
    InitStack(Q->stack_out);
}

int GetHead(Queue Q, dataType *e) {
    if (StackEmpty(*Q.stack_out)) {
        while (!StackEmpty(*Q.stack_in)) {
            dataType tmp;
            Pop(Q.stack_in, &tmp);
            Push(Q.stack_out, tmp);
        }
    }
    if (StackEmpty(*Q.stack_out)) return 0;
    GetTop(*Q.stack_out, e);
    return 1;
}

int QueueEmpty(Queue Q) {
    return StackEmpty(*Q.stack_in) && StackEmpty(*Q.stack_out);
}

int EnQueue(Queue *Q, dataType e) {
    if (Q->stack_in->top < MaxSize - 1) return Push(Q->stack_in, e);
    if (StackEmpty(*Q->stack_out)) {
        while (!StackEmpty(*Q->stack_in)) {
            dataType tmp;
            Pop(Q->stack_in, &tmp);
            Push(Q->stack_out, tmp);
        }
        return Push(Q->stack_in, e);
    }
    return 0;
}

int DeQueue(Queue *Q, dataType *e) {
    if (StackEmpty(*Q->stack_out)) {
        while (!StackEmpty(*Q->stack_in)) {
            dataType tmp;
            Pop(Q->stack_in, &tmp);
            Push(Q->stack_out, tmp);
        }
    }
    if (StackEmpty(*Q->stack_out)) return 0;
    return Pop(Q->stack_out, e);
}

void ClearQueue(Queue *Q) {
    InitStack(Q->stack_in);
    InitStack(Q->stack_out);
}

int QueueLength(Queue Q) {
    return StackLength(*Q.stack_in) + StackLength(*Q.stack_out);
}

void QueueToArray(Queue Q, dataType *seq) {
    int i = 0;
    Stack out_copy = *Q.stack_out;
    for (int j = out_copy.top; j >= 0; j--) {
        seq[i++] = out_copy.data[j];
    }
    Stack in_copy = *Q.stack_in;
    for (int j = 0; j <= in_copy.top; j++) {
        seq[i++] = in_copy.data[j];
    }
}

void outputStack(Stack *S) {
    int seq[MaxSize], i = 0;
    StackToArray(*S, seq);
    printf("Stack: ");
    for (i = 0; i < StackLength(*S); i++) {
        printf("%d", seq[i]);
        if (i < StackLength(*S) - 1) {
            printf(" ");
        }
    }
    printf("\n");
}


void outputQueue(Queue *Q) {
    int seq[MaxSize], i = 0;
    QueueToArray(*Q, seq);
    printf("Queue: ");
    for (i = 0; i < QueueLength(*Q); i++) {
        printf("%d", seq[i]);
        if (i < QueueLength(*Q) - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(int argc, char **argv) {
    Queue *Q = (Queue *) malloc(sizeof(Queue));
    InitQueue(Q);
    Stack *S = (Stack *) malloc(sizeof(Stack));
    InitStack(S);

    int mode, num, e, status;
    while (scanf("%d", &mode)) {
        if (mode == EXIT) {
            break;
        }
        switch (mode) {
            case ENQUEUE:
                num = 0;
                scanf("%d", &num);
                while (num > 0) {
                    num--;
                    scanf("%d", &e);
                    status = EnQueue(Q, e);
                }
                outputQueue(Q);
                break;
            case DEQUEUE:
                num = 0;
                scanf("%d", &num);
                while (num > 0) {
                    num--;
                    status = DeQueue(Q, &e);
                    if (status) {
                        printf("DeQueue: %d\n", e);
                        outputQueue(Q);
                    } else {
                        printf("DeQueue failed\n");
                    }
                }
                break;
            case GET_HEAD:
                status = GetHead(*Q, &e);
                if (status) {
                    printf("GetHead: %d\n", e);
                    outputQueue(Q);
                } else {
                    printf("GetHead failed\n");
                }
                break;
            case QUEUE_EMPTY:
                status = QueueEmpty(*Q);
                if (status) {
                    printf("The Queue is Empty\n");
                } else {
                    printf("The Queue is not Empty\n");
                    outputQueue(Q);
                }
                break;
            default:
                break;
        }
    }
    free(Q);
    free(S);
    return 0;
}
