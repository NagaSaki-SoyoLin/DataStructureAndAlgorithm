// 迷宫路径搜索与计数
#include <stdio.h>
#define MAXN 10

int m, n; // 迷宫的行数和列数
int cnt = 0; // 路径数
int maze[MAXN][MAXN]; // 迷宫，0表示可通行，1表示障碍
int vis[MAXN][MAXN] = {0}; // 访问标记
int dx[4] = {1, 0, -1, 0}; // x方向数组
int dy[4] = {0, 1, 0, -1}; // y方向数组

void dfs(int sx, int sy) {
    if (sx == m - 1 && sy == n - 1) {
        cnt++;
        return;
    }

    vis[sx][sy] = 1; // 标记当前位置为已访问
    for (int i = 0; i < 4; i++) {
        int nx = sx + dx[i], ny = sy + dy[i];
        if (nx >= 0 && nx < m && ny >= 0 && ny < n && maze[nx][ny] == 0 && !vis[nx][ny])
            dfs(nx, ny);
    }
    vis[sx][sy] = 0; // 回溯时取消标记
}

int main() {
    scanf("%d %d", &m, &n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            scanf("%d", &maze[i][j]);
    }

    if (maze[0][0] == 0 && maze[m - 1][n - 1] == 0)
        dfs(0, 0);

    printf("%d\n", cnt);
    return 0;
}
