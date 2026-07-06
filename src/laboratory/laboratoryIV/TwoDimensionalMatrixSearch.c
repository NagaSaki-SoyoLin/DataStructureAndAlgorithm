// 二维矩阵查找
#include <stdio.h>

// 在矩阵中查找，返回布尔值
int search(int m, int n, int matrix[m][n], int target) {
    int i = 0, j = n - 1;
    while (i < m && j >= 0) {
        if (matrix[i][j] == target) return 1;
        if (matrix[i][j] > target) j--;
        else i++;
    }
    return 0;
}

int main() {
    int m, n;
    scanf("%d %d", &m, &n);

    int matrix[m][n];
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &matrix[i][j]);

    int K;
    scanf("%d", &K);

    while (K--) {
        int target;
        scanf("%d", &target);
        if (search(m, n, matrix, target))
            printf("true\n");
        else printf("false\n");
    }

    return 0;
}
