// 邻接多重表——无向图的链式存储（了解即可）
#define MAX_VERTEX_NUM 100
#define VertexType int // 顶点类型
#define InfoType int // 顶点信息类型
#define VisitIf int // 访问标记类型

// 边的结构表示
typedef struct EBox {
    VisitIf mark; // 访问标记
    int ivex, jvex; // 该边依附的两个顶点的序号
    struct EBox *ilink, *jlink; // 分别指向依附这两个顶点的下一条边
    InfoType *info; // 该边信息指针
} EBox;

// 顶点的结构表示
typedef struct VexBox {
    VertexType data;
    EBox *firstedge; // 指向第一条依附该顶点的边
} VexBox;

// 邻接多重表
typedef struct {
    VexBox adjmulist[MAX_VERTEX_NUM];
    int vexnum, edgenum;
} AMLGraph;
