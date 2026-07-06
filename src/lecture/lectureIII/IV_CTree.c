// 树的孩子链表表示法
#define MAX_TREE_SIZE 100
typedef int Elem;

// 孩子结点结构
typedef struct CTNode {
    int child;
    struct CTNode *next;
} *ChildPtr;

// 双亲结点结构
typedef struct {
    Elem data;
    ChildPtr firstchild; // 孩子链的头指针
} CTBox;

// 树结构
typedef struct {
    CTBox nodes[MAX_TREE_SIZE];
    int r, n; // 根结点的位置和结点个数
} CTree;
