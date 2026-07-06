// 信封套娃
#include <stdio.h>
#define MAXN 100
#define max(a, b) ((a) > (b) ? (a) : (b))

struct Envelope {
    int width; // 宽度
    int height; // 高度
} envelope[MAXN];

// 按宽度升序排序，如果宽度相等按高度降序排序
void sort(int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (envelope[j].width > envelope[j + 1].width ||
                (envelope[j].width == envelope[j + 1].width &&
                 envelope[j].height < envelope[j + 1].height)) {
                struct Envelope temp = envelope[j];
                envelope[j] = envelope[j + 1];
                envelope[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n; // 信封个数
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%d %d", &envelope[i].width, &envelope[i].height);

    sort(n);
    int dp[n]; // dp[i]为以第i个元素结尾的最长严格递增子序列长度
    for (int i = 0; i < n; i++) {
        dp[i] = 1;
        for (int j = 0; j < i; j++) {
            if (envelope[j].width < envelope[i].width && envelope[j].height < envelope[i].height)
                dp[i] = max(dp[i], dp[j] + 1);
        }
    }

    int ans = 0;
    for (int i = 0; i < n; i++)
        ans = max(ans, dp[i]);
    printf("%d\n", ans);
    return 0;
}