// 树型结构：二叉树的镜像核计数
#include <stdio.h>
#include <stdlib.h>

const int MaxSize = 1000;

typedef struct Node {
    int val;
    struct Node *left, *right;
} BiNode, *BiTree;

BiTree buildTree() {
    char c = getchar();
    if (c == '#') {
        getchar();
        return NULL;
    }
    int val = c - '0';
    while ((c = getchar()) != ' ' && c != '\n') {
        val = val * 10 + c - '0';
    }
    BiTree root = (BiNode *) malloc(sizeof(BiNode));
    root->val = val;
    root->left = buildTree();
    root->right = buildTree();
    return root;
}

int isMirror(BiTree T1, BiTree T2) {
    if (T1 == NULL && T2 == NULL) return 1; // 都为空，则为镜像
    if (T1 == NULL || T2 == NULL) return 0; // 一个空一个非空，则不是镜像
    if (T1->val != T2->val) return 0; // 值不相等，则不是镜像
    // 递归判断左右子树是否为镜像
    return isMirror(T1->left, T2->right)
           && isMirror(T1->right, T2->left);
}

int getCoreSum(BiTree root) {
    if (root == NULL) return 0; // 空树，返回0
    // 镜像核的数量为左右子树的镜像核数量之和加上当前节点是否为镜像核
    return getCoreSum(root->left) + getCoreSum(root->right)
           + isMirror(root->left, root->right);
}

int main() {
    BiTree root = buildTree();
    printf("%d", getCoreSum(root));
    free(root);
    return 0;
}
