//5003 有序数组的插入操作
#include <stdio.h>

int main(void) {
    int n;
    scanf("%d", &n);
    int nums[n];
    for (int i = 0; i < n; i++) scanf("%d", &nums[i]);
    int val;
    scanf("%d", &val);

    nums[++n - 1] = 0;
    if (val >= nums[n - 2]) nums[n - 1] = val;
    else {
        for (int i = 0; i < n - 1; i++) {
            if (val >= nums[i] && val <= nums[i + 1]) {
                for (int j = n - 1; j > i + 1; j--) nums[j] = nums[j - 1];
                nums[i + 1] = val;
                break;
            }
        }
    }

    for (int i = 0; i < n - 1; i++) printf("%d ", nums[i]);
    printf("%d", nums[n - 1]);

    return 0;
}
