// 疯狂的采药
#include <stdio.h>
#define MAXN 1000
#define max(a, b) ((a) > (b) ? (a) : (b))

int main() {
    int C, n; // 采药的时间和草药数目
    scanf("%d %d", &C, &n);
    int c[MAXN], w[MAXN]; // c[i]采摘第i种草药的时间和w[i]该草药的价值
    for (int i = 1; i <= n; i++)
        scanf("%d %d", &c[i], &w[i]);

    int dp[MAXN] = {0}; // dp[j]为采摘总时间为j时，能采药的最大总价值
    for (int i = 1; i <= n; i++)
        for (int j = c[i]; j <= C; j++)
            dp[j] = max(dp[j], dp[j - c[i]] + w[i]);

    printf("%d\n", dp[C]);
    return 0;
}