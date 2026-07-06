// 有向图的十字链表存储表示（了解即可）
#define MAX_VERTEX_NUM 100
#define VextexType int // 顶点类型
#define InfoType int // 顶点信息类型

// 弧的结构表示
typedef struct ArcBox {
    int tailvex, headvex; // 弧头和弧尾的序号
    struct ArcBox *hlink, *tlink; // 指向下一个有相同弧头或弧尾的弧结点
    InfoType *info; // 该弧相关信息
} ArcBox;

// 顶点的结构表示
typedef struct VexNode {
    VextexType data; // 顶点信息数据
    ArcBox *firstin, *firstout; // 指向该顶点的第一条入弧和出弧
} VexNode;

// 图的结构表示
typedef struct {
    VexNode xlist[MAX_VERTEX_NUM]; // 顶点结点（表头向量）
    int vexnum, arcnum; // 有向图的当前顶点数和弧数
} OLGraph;
