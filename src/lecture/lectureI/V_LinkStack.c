// 链栈
typedef int dataType;

typedef struct SNode {
    dataType data; // 数据域
    struct SNode *next; // 链域
} SNode, *LinkStack;

// 链栈的头结点作为栈顶位置
