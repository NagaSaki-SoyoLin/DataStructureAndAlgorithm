// 数字排序
#include <stdio.h>
#define MAXN 100

// 映射关系
struct reflect {
    int prev; // 映射前的数
    int next; // 映射后的数
} nums[MAXN];

int n; // nums元素个数
int mapping[10]; // 映射关系

// 按照mapping映射关系将prev转为next
void transform() {
    for (int i = 0; i < n; i++) {
        int prev = nums[i].prev;

        // 特殊处理 0
        if (prev == 0) {
            nums[i].next = mapping[0];
            continue;
        }

        int next = 0, j = 0;
        while (prev != 0) {
            int digit = mapping[prev % 10];
            prev /= 10;
            for (int k = 0; k < j; k++)
                digit *= 10;
            next += digit;
            j++;
        }
        nums[i].next = next;
    }
}

// 按照next非递减排序
void sort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (nums[j].next > nums[j + 1].next) {
                struct reflect temp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = temp;
            }
        }
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < 10; i++)
        scanf("%d", &mapping[i]);
    for (int i = 0; i < n; i++)
        scanf("%d", &nums[i].prev);

    transform();
    sort();

    for (int i = 0; i < n; i++)
        printf("%d ", nums[i].prev);
    return 0;
}