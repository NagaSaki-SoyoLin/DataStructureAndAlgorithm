// 树的二叉链表——孩子兄弟表示法
#include <stdio.h>
typedef int Elem;

// 结点结构
typedef struct CSNode {
    Elem data;
    // 指针域指向第一个孩子结点和右边第一个兄弟结点
    struct CSNode *firstchild, *nextsibling;
} CSNode, *CSTree;

// 访问函数
void visit(Elem e) {
    printf("%d ", e);
}

// 树的先根遍历递归算法
void preordertree(const CSNode *root) {
    // root为一般树的根结点
    if (root != NULL) {
        visit(root->data); // 访问根结点
        preordertree(root->firstchild);
        preordertree(root->nextsibling);
    }
}

// 树的后根遍历递归算法
void postordertree(const CSNode *root) {
    // root为一般树的根结点
    if (root != NULL) {
        postordertree(root->firstchild);
        visit(root->data);
        postordertree(root->nextsibling);
    }
}

// 引入队列的头文件
#define QElemType CSTree
#include "../lectureI/XII_Queue.h"

// 树的按层次遍历
void levelordertree(const CSTree root) {
    if (root == NULL) return; // 空树，直接返回
    Queue Q; // 定义一个队列
    InitQueue(&Q); // 初始化队列
    EnQueue(&Q, root); // 根结点入队
    while (!QueueEmpty(Q)) {
        // 队列不为空时循环
        CSTree p; // p指向队头结点
        DeQueue(&Q, &p); // 出队，p指向当前结点
        visit(p->data); // 访问当前结点
        p = p->firstchild; // 指向第一个孩子结点
        while (p != NULL) {
            // 孩子结点不为空时循环
            EnQueue(&Q, p); // 孩子结点入队
            p = p->nextsibling; // 指向右边第一个兄弟结点
        }
    }
}

// 求最大值
int max(int a, int b) {
    return a > b ? a : b;
}

// 求森林的深度的算法
int TreeDepth(CSTree T) {
    // T是森林
    if (!T) return 0;
    int h1 = TreeDepth(T->firstchild); // 森林中第一棵树的子树森林的深度
    int h2 = TreeDepth(T->nextsibling); // 森林中其他子树构成的森林的深度，与T在同一层
    return max(h1 + 1, h2);
}
