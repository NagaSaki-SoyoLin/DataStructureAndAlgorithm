// 树的双亲表示法
#define MAX 100
typedef int Elem;

// 结点结构
typedef struct PTNode {
    Elem data;
    int parent; // 双亲位置域
} PTNode;

// 树结构
typedef struct {
    PTNode nodes[MAX];
    int r, n; // 根结点的位置和结点个数
} PTree;
