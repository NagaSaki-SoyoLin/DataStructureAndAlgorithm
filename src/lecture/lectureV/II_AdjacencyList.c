// 邻接表——链式存储
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTEX_NUM 100
#define VertexType int // 顶点类型
#define InfoType int // 顶点信息类型

// 边表的存储类型
typedef struct ArcNode {
    int adjvex; // 该弧所指向的顶点的位置
    struct ArcNode *nextarc; // 指向下一条弧的指针
    InfoType *info; // 可以存储图中边的权值
} ArcNode;

// 顶点表的存储类型
typedef struct VNode {
    VertexType data; // 顶点信息
    ArcNode *firstarc; // 指向第一条依附该顶点的弧
} VNode, AdjList[MAX_VERTEX_NUM];

// 图的存储
typedef struct {
    AdjList vertices;
    int vexnum, arcnum; // 图的当前顶点数和弧数
    int kind; // 图的类型
} ALGraph;

// 邻接表的建立——无向图
void CreateALGraph(ALGraph *G) {
    int i, j;
    // 读入顶点信息并初始化
    for (i = 0; i < G->vexnum; i++) {
        scanf("%d", &G->vertices[i].data);
        G->vertices[i].firstarc = NULL;
    }
    // 建立边表
    for (int k = 0; k < G->arcnum; k++) {
        scanf("%d%d", &i, &j);
        // 将s插入顶点i的边表头部
        ArcNode *s = (ArcNode *) malloc(sizeof(ArcNode));
        s->adjvex = j;
        s->nextarc = G->vertices[i].firstarc;
        s->info = NULL;
        G->vertices[i].firstarc = s;
        // 将s插入顶点j的边表头部
        s = (ArcNode *) malloc(sizeof(ArcNode));
        s->adjvex = i;
        s->nextarc = G->vertices[j].firstarc;
        s->info = NULL;
        G->vertices[j].firstarc = s;
    } // 对于无向图要插入两次，i后和j后
}

// 深度优先搜索算法——图用邻接表存储
int visited[MAX_VERTEX_NUM] = {0};
ALGraph g;

void DFSL(int i) {
    printf("node:%d\n", g.vertices[i].data);
    visited[i] = 1; // 标识当前结点为访问过
    ArcNode *p = g.vertices[i].firstarc; // 得到当前结点的一条边
    while (p != NULL) {
        if (!visited[p->adjvex]) // 如果存在边并未被访问过
            DFSL(p->adjvex);
        p = p->nextarc;
    }
}

// 引入队列的头文件
#define QElemType VRType
#include "../lectureI/XII_Queue.h"

// 广度优先搜索算法——图用邻接表表示
void BFSL(int k) {
    Queue *Q = (Queue *) malloc(sizeof(Queue));
    InitQueue(Q);
    EnQueue(Q, k);
    visited[k] = 1;
    while (!QueueEmpty(*Q)) {
        int i;
        DeQueue(Q, &i);
        ArcNode *p = g.vertices[i].firstarc; // G为邻接表数组
        while (p != NULL) {
            // 访问p的整个链
            if (!visited[p->adjvex]) {
                visited[p->adjvex] = 1;
                EnQueue(Q, p->adjvex);
            }
            p = p->nextarc;
        }
    }
}

// 对各顶点求入度indegree[0...vexnum-1]
void FindInDegree(ALGraph G, int indegree[]) {
    for (int i = 0; i < G.vexnum; i++) {
        ArcNode *p = G.vertices[i].firstarc;
        while (p) {
            indegree[p->adjvex]++;
            p = p->nextarc;
        }
    }
}

// 引入栈的头文件
#define dataType VertexType
#include "../lectureI/XI_Stack.h"

// 拓扑排序算法——邻接表存储
int TopologicalSort(ALGraph G) {
    Stack *S = (Stack *) malloc(sizeof(Stack));
    int i;
    int indegree[MAX_VERTEX_NUM] = {0};
    FindInDegree(G, indegree); // 对各顶点求入度
    InitStack(S); // 建零入度顶点栈S
    // 入度为0者进栈
    for (i = 0; i < G.vexnum; ++i)
        if (!indegree[i]) Push(S, i);
    int count = 0; // 对输出顶点计数
    while (!StackEmpty(S)) {
        Pop(S);
        printf("%d ", G.vertices[i].data);
        ++count; // 输出i号顶点并计数
        for (ArcNode *p = G.vertices[i].firstarc; p; p = p->nextarc) {
            // 对i号顶点的每个邻接点的入度减1
            int k = p->adjvex;
            if (!(--indegree[k])) Push(S, k); // 入度为0的入栈
        }
    }
    if (count < G.vexnum) return 0; // 有回路
    return 1;
}

// 关键路径算法——全局数组
int ve[MAX_VERTEX_NUM]; // 事件的最早发生时间
int vl[MAX_VERTEX_NUM]; // 事件的最迟发生时间

// 关键路径算法详解——求事件的最早发生时间
int TopologicalOrder(ALGraph G, Stack *T) {
    // 修改后的拓扑排序只是添加了求事件的最早发生时间
    Stack *S = (Stack *) malloc(sizeof(Stack));
    int count = 0;
    int indegree[MAX_VERTEX_NUM];
    InitStack(S); // S为零入度顶点栈
    memset(indegree, 0, sizeof(indegree));
    FindInDegree(G, indegree);
    for (int j = 0; j < G.vexnum; ++j)
        if (indegree[j] == 0) Push(S, j); // 建零入度顶点栈S，入度为0者进栈
    InitStack(T); // 建拓扑序列顶点栈T
    count = 0;
    for (int i = 0; i < G.vexnum; i++) ve[i] = 0; // 初始化
    while (!StackEmpty(S)) {
        int j = Pop(S);
        Push(T, j);
        ++count; // 顶点j入T栈并计数
        for (ArcNode *p = G.vertices[j].firstarc; p; p = p->nextarc) {
            int k = p->adjvex;
            if (--indegree[k] == 0) Push(S, k); // 对j的每个邻接点的入度减1，若入度减为0，则入栈
            if (p->info && ve[j] + *(p->info) > ve[k]) // 求事件的最早发生时间ve
                ve[k] = ve[j] + *(p->info); // *(p->info)=dut(<j,k>)
        }
    }
    free(S);
    if (count < G.vexnum) return 0; // 有回路
    return 1;
}

// 关键路径算法详解——求事件的最迟发生时间和关键路径
int CriticalPath(ALGraph G) {
    // G为有向网，输出G的各项关键活动
    Stack *T = (Stack *) malloc(sizeof(Stack));
    int j, k, dut;
    ArcNode *p;
    if (!TopologicalOrder(G, T))
        return 0;
    for (int a = 0; a < G.vexnum; a++) // 初始化顶点事件的最迟发生时间
        vl[a] = ve[G.vexnum - 1]; // 默认ve数组最后一个元素为汇点
    while (!StackEmpty(T)) {
        // 按拓扑逆序求各顶点的vl值，出栈次序正好为拓扑逆序
        j = Pop(T);
        for (p = G.vertices[j].firstarc; p; p = p->nextarc) {
            k = p->adjvex;
            dut = p->info ? *(p->info) : 0; // dut<j,k>
            if (vl[k] - dut < vl[j]) vl[j] = vl[k] - dut;
        }
    }
    for (j = 0; j < G.vexnum; ++j) // 求ee,el和关键活动
        for (p = G.vertices[j].firstarc; p; p = p->nextarc) {
            k = p->adjvex;
            dut = p->info ? *(p->info) : 0;
            int ee = ve[j];
            int el = vl[k] - dut;
            char tag = (ee == el) ? '*' : ' ';
            printf("<%d,%d> dut=%d ee=%d el=%d %c\n", j, k, dut, ee, el, tag); // 输出关键活动
        }
    free(T);
    return 1;
}
