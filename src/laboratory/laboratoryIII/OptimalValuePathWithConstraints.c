// 带约束的最优价值路径
#include <limits.h>
#include <stdio.h>
#include <string.h>
#define MAXN 200
#define max(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    int data[MAXN];
    int front, rear;
} Queue;

void InitQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

int isEmpty(const Queue *q) {
    return q->front == q->rear;
}

void EnQueue(Queue *q, int val) {
    q->data[q->rear++] = val;
}

int DeQueue(Queue *q) {
    return q->data[q->front++];
}

// 对有向图进行拓扑排序，结果存入topo数组
void topoSort(int N, int W[MAXN][MAXN], int topo[MAXN]) {
    int inDegree[MAXN] = {0}; // 初始化各顶点的入度为零
    // 计算每个顶点的入度，若W[u][v]非零则v的入度+1
    for (int u = 1; u <= N; u++)
        for (int v = 1; v <= N; v++)
            if (W[u][v]) inDegree[v]++;

    Queue Q;
    InitQueue(&Q);
    // 将所有初始入度为0的顶点入队
    for (int i = 1; i <= N; i++)
        if (inDegree[i] == 0) EnQueue(&Q, i);

    int idx = 1; // topo数组的当前写入位置
    // 依次取出队首顶点，加入拓扑序列，并更新其邻居的入度
    while (!isEmpty(&Q)) {
        int u = DeQueue(&Q);
        topo[idx++] = u;
        // 遍历u的所有出边，将对应邻居的入度减1
        for (int v = 1; v <= N; v++) {
            if (W[u][v] != 0) {
                inDegree[v]--;
                if (inDegree[v] == 0) EnQueue(&Q, v);
            }
        }
    }
}

int main() {
    int N, M, C; // 顶点数、弧数和成本上限
    scanf("%d %d %d", &N, &M, &C);
    int S, T; // 起点顶点和终点顶点的编号
    scanf("%d %d", &S, &T);
    int V[MAXN]; // V[i]为第i个顶点的价值
    for (int i = 1; i <= N; i++)
        scanf("%d", &V[i]);
    int W[MAXN][MAXN] = {0}; // W[u][v]为0表示u->v不存在
    for (int i = 1; i <= M; i++) {
        int u, v, w; // 描述一条从u指向v的弧，其成本为w
        scanf("%d %d %d", &u, &v, &w);
        W[u][v] = w;
    }

    int topo[MAXN];
    topoSort(N, W, topo);
    int dp[MAXN][MAXN]; // dp[v][c]表示从起点S出发，到达顶点v且花费总成本为c时所获得的最大总价值
    memset(dp, 0x80, sizeof(dp)); // 初始化为0x80000000，即INT_MIN
    dp[S][0] = V[S]; // 起点s的初始状态

    for (int i = 1; i <= N; i++) {
        int u = topo[i];
        for (int v = 1; v <= N; v++) {
            if (W[u][v] == 0) continue;
            for (int c = 0; c <= C; c++)
                if (c + W[u][v] <= C && dp[u][c] != INT_MIN)
                    dp[v][c + W[u][v]] = max(dp[v][c + W[u][v]], dp[u][c] + V[v]);
        }
    }

    int ans = INT_MIN;
    for (int c = 0; c <= C; c++)
        ans = max(ans, dp[T][c]);
    if (ans == INT_MIN) printf("-1\n");
    else printf("%d\n", ans);
    return 0;
}
