// 布隆过滤器
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOOM_SIZE 10000  // 布隆过滤器位数组大小
#define NUM_HASHES 3      // 使用的哈希函数数量

typedef struct {
    unsigned char *bit_array;
    int size;
} BloomFilter;

// 初始化布隆过滤器
BloomFilter *bloom_init(int size) {
    BloomFilter *filter = (BloomFilter *) malloc(sizeof(BloomFilter));
    filter->size = size;
    filter->bit_array = (unsigned char *) calloc((size + 7) / 8, sizeof(unsigned char));
    return filter;
}

// 释放布隆过滤器
void bloom_free(BloomFilter *filter) {
    free(filter->bit_array);
    free(filter);
}

// 设置位数组中的某一位为1
void set_bit(const BloomFilter *filter, unsigned int index) {
    // index/8 确定所在字节, index%8 确定字节内偏移位
    // 用按位或(|=)将对应位置1, 不影响其他位
    filter->bit_array[index / 8] |= (1 << (index % 8));
}

// 检查位数组中的某一位是否为1, 返回1表示已设置, 0表示未设置
int get_bit(const BloomFilter *filter, unsigned int index) {
    // 用按位与(&)和掩码(1<<offset)提取指定位, 非零则该位为1
    return (filter->bit_array[index / 8] & (1 << (index % 8))) != 0;
}

// 哈希函数1: djb2 算法
// 经典字符串哈希, 通过 hash = hash * 33 + char 逐字符累积
unsigned int hash1(const char *str) {
    unsigned int hash = 5381; // 初始种子值
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c (位优化: <<5等效*32, +hash补齐*33)
    }
    return hash;
}

// 哈希函数2: sdbm 算法
// 另一种常用字符串哈希, 通过位移和减法的组合减少碰撞
unsigned int hash2(const char *str) {
    unsigned int hash = 0;
    int c;
    while ((c = *str++)) {
        hash = c + (hash << 6) + (hash << 16) - hash; // sdbm核心公式
    }
    return hash;
}

// 哈希函数3: FNV-1a 算法
// Fowler-Noll-Vo 哈希的变体, 先异或再乘, 分布均匀, 适合布隆过滤器
unsigned int hash3(const char *str) {
    unsigned int hash = 2166136261u; // FNV offset basis (32位)
    while (*str) {
        hash ^= (unsigned char) *str++; // 先与当前字节异或
        hash *= 16777619u; // 再乘以FNV prime
    }
    return hash;
}

// 添加元素到布隆过滤器: 用所有哈希函数计算位置, 将对应位全部置1
void bloom_add(const BloomFilter *filter, const char *item) {
    // 对每个哈希函数计算位置并设置对应位, 取模确保不越界
    set_bit(filter, hash1(item) % filter->size);
    set_bit(filter, hash2(item) % filter->size);
    set_bit(filter, hash3(item) % filter->size);
}

// 检查元素是否可能在布隆过滤器中
// 返回1: 可能在(所有对应位均为1, 存在误判可能)
// 返回0: 一定不在(至少一个对应位为0, 布隆过滤器无假阴性)
int bloom_check(const BloomFilter *filter, const char *item) {
    // 三个哈希位置必须全部为1才返回1, 任何一个为0则说明该元素一定不存在
    if (!get_bit(filter, hash1(item) % filter->size)) return 0;
    if (!get_bit(filter, hash2(item) % filter->size)) return 0;
    if (!get_bit(filter, hash3(item) % filter->size)) return 0;
    return 1; // 所有位均为1, 元素可能存在(可能有假阳性)
}

int main() {
    // 创建布隆过滤器
    BloomFilter *filter = bloom_init(BLOOM_SIZE);

    int m;
    char str_add[100];
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        scanf("%s", str_add);
        bloom_add(filter, str_add);
    }

    int n;
    char str_check[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%s", str_check);
        printf("%d\n", bloom_check(filter, str_check));
    }

    // 释放过滤器
    bloom_free(filter);

    return 0;
}