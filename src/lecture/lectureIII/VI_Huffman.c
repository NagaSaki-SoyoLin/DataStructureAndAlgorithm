#include <stdio.h>
#include <float.h>
#define n 100

typedef struct {
    float weight; // 权值
    int lch, rch, parent; // 左孩子、右孩子、父结点
} Hufmtree; // Huffman树结点结构

// 用一维数组存储m=2n-1个结点
// 其中下标0到n-1个元素对应n个叶子结点
// 下标n到m-1对应新建的内部节点
int m = 2 * n - 1;
Hufmtree tree[2 * n - 1];

void CreatHuffmanTree() {
    for (int i = 0; i < m; i++) {
        // 初始化
        tree[i].weight = 0.0f;
        tree[i].lch = -1;
        tree[i].rch = -1;
        tree[i].parent = -1;
    }
}


int Huffmantree() {
    // 步骤1：初始化权值
    float w;
    int i;
    for (i = 0; i < n; i++) {
        scanf("%f", &w);
        tree[i].weight = w;
    }
    // 步骤2：建Huffman树，把合并后的结点放入向tree[n]~tree[m]
    for (i = n; i < m; i++) {
        // 步骤2.1：选择parent为-1且weight最小的两个结点，其序号赋值为p1和p2
        int p1 = -1, p2 = -1; // 两个根结点在向量tree中的下标
        float small1 = FLT_MAX, small2 = FLT_MAX; // small1和small2分别记录当前最小的权重
        for (int j = 0; j < i; j++) {
            if (tree[j].parent == -1) {
                if (tree[j].weight < small1) {
                    small2 = small1; // 改变最小权，次小权及其位置
                    small1 = tree[j].weight; // 找出最小的权值
                    p2 = p1;
                    p1 = j;
                } else if (tree[j].weight < small2) {
                    small2 = tree[j].weight; // 改变次小权及位置
                    p2 = j;
                }
            }
        }
        // 步骤2.2：新建新结点，作为p1和p2的父结点，存放在tree[i]
        tree[p1].parent = i;
        tree[p2].parent = i;
        tree[i].lch = p1;
        tree[i].rch = p2;
        tree[i].weight = tree[p1].weight + tree[p2].weight;
    }
    return 0;
}

// 另一种数据结构方法：用tag标志位
typedef struct {
    float weight;
    int lch, rch;
    int tag; // tag=0结点独立，tag=1结点已并入树中
} hufftree;
