// 顺序栈
#define Maxsize 1000
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef int dataType;

typedef struct {
    dataType data[Maxsize];
    int top; // 栈顶指针
} Stack;

// 置空栈
void InitStack(Stack *s) {
    s->top = -1;
}

// 判栈空
int StackEmpty(const Stack *s) {
    return s->top == -1;
}

// 判栈满
int StackFull(const Stack *s) {
    return s->top == Maxsize - 1;
}

// 进栈操作
void Push(Stack *s, dataType x) {
    if (StackFull(s)) printf("overflow");
    else s->data[++s->top] = x;
}

// 出栈操作
dataType Pop(Stack *s) {
    if (StackEmpty(s)) {
        printf("underflow");
        return INT_MAX;
    }
    return s->data[s->top--]; // 返回当前栈顶元素
}

#define STACK_INIT_SIZE 100 // 栈容量
#define STACKINCREMENT 10 // 栈增量

typedef struct {
    dataType *base; // 基地址
    dataType *top; // 栈顶指针
    int stacksize; // 栈容量
} SeqStack;

// 栈初始化算法
int InitSeqStack(SeqStack *S) {
    S->base = (dataType *) malloc(STACK_INIT_SIZE * sizeof(dataType));
    if (!S->base) return 0; // 存储分配失败
    S->top = S->base;
    S->stacksize = STACK_INIT_SIZE;
    return 1;
}

// 入栈操作演示
int SeqStackPush(SeqStack *S, dataType e) {
    if (S->top - S->base >= S->stacksize) {
        // 栈满，追加存储空间
        S->base = (dataType *) realloc(S->base, (S->stacksize + STACKINCREMENT) * sizeof(dataType));
        if (!S->base) return 0; // 存储分配失败
        S->top = S->base + S->stacksize;
        S->stacksize += STACKINCREMENT;
    }
    *S->top++ = e; // 先传数据再移动指针
    return 1;
}
