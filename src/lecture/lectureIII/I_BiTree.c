// 二叉树
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
typedef int DataType;

// 二叉链表存储二叉树
typedef struct node {
    DataType data; // 数据域
    struct node *lch, *rch; // 左指针域，右指针域
} BiTNode, *BiTree;

// 引入栈的头文件
#define dataType BiTree
#include "../lectureI/XI_Stack.h"

// 引入队列的头文件
#define QElemType BiTree
#include "../lectureI/XII_Queue.h"

// 访问函数
void visit(DataType e) {
    printf("%d ", e);
}

// 先序遍历递归算法
void Prev(BiTree T) {
    if (T) {
        visit(T->data); // 访问根结点
        Prev(T->lch); // 先序遍历左子树
        Prev(T->rch); // 先序遍历右子树
    }
}

// 中序遍历递归算法
void Mid(BiTree T) {
    if (T) {
        Mid(T->lch); // 中序遍历左子树
        visit(T->data); // 访问根结点
        Mid(T->rch); // 中序遍历右子树
    }
}

// 后序遍历递归算法
void Post(BiTree T) {
    if (T) {
        Post(T->lch); // 后序遍历左子树
        Post(T->rch); // 后序遍历右子树
        visit(T->data); // 访问根结点
    }
}

// 层序遍历算法
void Level(BiTree T) {
    if (!T) return; // 处理空树
    Queue *Q = (Queue *) malloc(sizeof(Queue)); // 申请一个队列
    InitQueue(Q); // 初始化队列
    EnQueue(Q, T); // 根结点入队列
    BiTNode *p; // 出队列的结点
    while (!QueueEmpty(*Q)) {
        DeQueue(Q, &p); // 出队列
        visit(p->data); // 访问结点
        if (p->lch) EnQueue(Q, p->lch); // 左子树入队列
        if (p->rch) EnQueue(Q, p->rch); // 右子树入队列
    }
    free(Q); // 释放队列
}

// 先遍历左子树，所以当经过一个结点时，
// 如果其有左子树，先访问其左子树，此时将其入栈，
// 以便从左子树返回时，通过栈找到回到之前经过但未访问的结点
BiTNode *GoFarLeft(BiTree T, Stack *S) {
    //找到左子树的最左下的结点
    if (!T) return NULL;
    while (T->lch) {
        Push(S, T);
        T = T->lch;
    }
    return T;
}

// 中序遍历的非递归算法
void Inorder_I(BiTree T) {
    Stack *S = (Stack *) malloc(sizeof(Stack));
    InitStack(S);
    BiTNode *t = GoFarLeft(T, S); // 找到最左下的结点
    while (t) {
        visit(t->data);
        if (t->rch) t = GoFarLeft(t->rch, S); // 从右子树根结点出发，继续往左走
        else if (!StackEmpty(S)) t = Pop(S); // 栈不空时退栈
        else t = NULL; // 栈空表明遍历结束
    }
    free(S);
}

// 二叉树的生成的递归算法
BiTree creat() {
    int x;
    scanf("%d", &x);
    if (x == INT_MAX) return NULL;
    BiTree t = (BiTree) malloc(sizeof(BiTNode));
    t->data = x;
    t->lch = creat();
    t->rch = creat();
    return t;
}

// 求二叉树的叶子数
int countleaf(BiTree t, int num) {
    if (t != NULL) {
        if (t->lch == NULL && t->rch == NULL) num++;
        num = countleaf(t->lch, num);
        num = countleaf(t->rch, num);
    }
    return num;
}

// 求二叉树的深度
int treedepth(BiTree t) {
    int h;
    if (t == NULL) h = 0; // 递归停止条件
    else {
        int lh = treedepth(t->lch);
        int rh = treedepth(t->rch);
        if (lh >= rh) h = lh + 1;
        else h = rh + 1;
    }
    return h;
}

// 判断两株二叉树是否等价
int EQUAL(BiTree t1, BiTree t2) {
    if (t1 == NULL && t2 == NULL) return 1; // 两树都空，等价
    if (t1 == NULL || t2 == NULL) return 0; // 一空一非空，不等价
    if (t1->data != t2->data) return 0; // 根结点值不同，不等价
    return EQUAL(t1->lch, t2->lch) && EQUAL(t1->rch, t2->rch); // 递归比较左右子树
}

// 二叉树的复制
BiTree COPY(BiTree oldtree) {
    if (oldtree != NULL) {
        BiTree temp = (BiTree) malloc(sizeof(BiTNode));
        temp->lch = COPY(oldtree->lch);
        temp->rch = COPY(oldtree->rch);
        temp->data = oldtree->data;
        return temp;
    }
    return NULL;
}
