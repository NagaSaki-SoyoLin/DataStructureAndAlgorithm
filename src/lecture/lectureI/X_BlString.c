// 串的链式存储结构

#define BLOCK_SIZE 4

// 块结点的类型定义
typedef struct Blstrtype {
    char data[BLOCK_SIZE];
    struct Blstrtype *next;
} BNode;

// 块链串的类型定义
typedef struct {
    BNode *head, *tail; // 头指针和尾指针
    int Strlen; // 当前长度
} BlString;
