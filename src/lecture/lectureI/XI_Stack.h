// 辅助二叉树的顺序栈

#ifndef HITSZDATASTRUCTUREALGORITHM_STACK_H
#define HITSZDATASTRUCTUREALGORITHM_STACK_H

#define Maxsize 1000
#ifndef dataType
#endif
#include <stdio.h>
#include <limits.h>

typedef struct {
    dataType data[Maxsize];
    int top; // 栈顶指针
} Stack;

// 置空栈
inline void InitStack(Stack *s) {
    s->top = -1;
}

// 判栈空
inline int StackEmpty(const Stack *s) {
    return s->top == -1;
}

// 判栈满
inline int StackFull(const Stack *s) {
    return s->top == Maxsize - 1;
}

// 进栈操作
inline void Push(Stack *s, dataType x) {
    if (StackFull(s)) printf("overflow");
    else s->data[++s->top] = x;
}

// 出栈操作
inline dataType Pop(Stack *s) {
    if (StackEmpty(s)) {
        printf("underflow");
        return NULL;
    }
    return s->data[s->top--]; // 返回当前栈顶元素
}

#endif //HITSZDATASTRUCTUREALGORITHM_STACK_H
