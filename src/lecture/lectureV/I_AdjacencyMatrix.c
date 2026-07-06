// 邻接矩阵——顺序存储
#include <stdio.h>
#define MAX_VERTEX_NUM 100
#define VRType int // 顶点关系类型
#define InfoType int // 顶点信息类型
#define GraphKind int // 图的种类标志

// 弧的定义
typedef struct ArcCell {
    VRType adj; // // VRType是顶点关系类型
    // 对无权图，用1或0表示相邻否
    // 对带权图，则为权值类型
    InfoType *info; // 该弧相关信息的指针
} ArcCell, AdjMatrix[MAX_VERTEX_NUM][MAX_VERTEX_NUM]; // 邻接矩阵表示弧

// 图的定义
typedef struct {
    InfoType vexs[MAX_VERTEX_NUM]; // 顶点信息
    AdjMatrix arcs; // 弧的信息
    int vexnum, arcnum; // 顶点数，弧数
    GraphKind kind; // 图的种类标志（有向图、无向图、有向网和无向网）
} MGraph;

// 深度优先搜索算法——图用邻接矩阵存储
int visited[MAX_VERTEX_NUM] = {0}; // 访问标志数组
MGraph G;

void DFS(int i) {
    printf("node:%c\n ", G.vexs[i]);
    visited[i] = 1;
    for (int j = 0; j < G.vexnum; j++) {
        if (G.arcs[i][j].adj == 1 && !visited[j])
            DFS(j);
    }
}

// 引入队列的头文件
#define QElemType VRType
#include "../lectureI/XII_Queue.h"

// 广度优先搜索算法——图用邻接矩阵表示
void BFS(int k) {
    Queue *Q = (Queue *) malloc(sizeof(Queue));
    InitQueue(Q);
    EnQueue(Q, k); // 当前访问结点入队
    visited[k] = 1;
    while (!QueueEmpty(*Q)) {
        int i;
        DeQueue(Q, &i); // 让当前结点出队
        for (int j = 0; j < G.vexnum; j++) // 访问这一行所有结点
            if (G.arcs[i][j].adj == 1 && !visited[j]) {
                // 如果当前结点有边且下一结点未被访问
                visited[j] = 1;
                EnQueue(Q, j);
            }
    }
    free(Q);
}
