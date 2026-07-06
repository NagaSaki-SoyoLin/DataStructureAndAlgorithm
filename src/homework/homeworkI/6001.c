//6001 括号匹配
#include <stdio.h>
#include <string.h>
#define MaxSize 100

typedef struct {
    char data[MaxSize];
    int top;
} Stack;

void Init(Stack *S) {
    S->top = -1;
}

int Empty(Stack S) {
    return S.top == -1;
}

void Push(Stack *S, char e) {
    if (S->top != MaxSize - 1) S->data[++S->top] = e;
}

char Pop(Stack *S) {
    if (!Empty(*S)) return S->data[S->top--];
    return ' ';
}

char Top(Stack S) {
    if (!Empty(S)) return S.data[S.top];
    return ' ';
}

int main(void) {
    char str[MaxSize];
    scanf("%s", str);

    Stack s;
    Init(&s);
    int flag = 1;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '(' || str[i] == '[' || str[i] == '{') Push(&s, str[i]);
        else {
            if ((str[i] == ')' && Top(s) != '(')
                || (str[i] == ']' && Top(s) != '[')
                || (str[i] == '}' && Top(s) != '{')
            ) {
                flag = 0;
                break;
            }
            Pop(&s);
        }
    }
    if (!Empty(s)) flag = 0;

    if (flag) printf("True\n");
    else printf("False\n");

    return 0;
}
