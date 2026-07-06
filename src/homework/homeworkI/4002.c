//4002 逆波兰式求值
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define MaxSize 100

typedef struct {
    int num[MaxSize];
    int top;
} Stack;

void Init(Stack *S) {
    S->top = -1;
}

void Push(Stack *S, int e) {
    if (S->top != MaxSize - 1) S->num[++S->top] = e;
}

int Pop(Stack *S) {
    if (S->top != -1) return S->num[S->top--];
    return 0;
}

int calc(char c, int a, int b) {
    if (c == '+') return a + b;
    if (c == '-') return a - b;
    if (c == '*') return a * b;
    return a / b;
}

int main(void) {
    int n;
    scanf("%d", &n);
    char tokens[n][10];
    for (int i = 0; i < n; i++) scanf("%s", tokens[i]);

    Stack s;
    Init(&s);
    for (int i = 0; i < n; i++) {
        if (isdigit(tokens[i][0])) Push(&s, atoi(tokens[i]));
        else {
            int b = Pop(&s), a = Pop(&s);
            Push(&s, calc(tokens[i][0], a, b));
        }
    }

    printf("%d", Pop(&s));
    return 0;
}
