// 线索二叉树（以中序线索树为例）
#include <stdio.h>
#include <stdlib.h>
typedef int DataType;

// 线索链表的结点结构
typedef struct node {
    DataType data; // 数据域
    struct node *lch, *rch; // 左指针域，右指针域
    int ltag, rtag; // 0: 指针, 1: 线索（指向前驱或后继）
} threadbithptr, *BiThrTree;

// 访问函数
void visit(DataType e) {
    printf("%d ", e);
}

// 查找——在中序线索树中找结点*p的中序后继
threadbithptr *Inordernext(const threadbithptr *p) {
    if (p->rtag == 1) return p->rch; // 右子树空，后继即为p->rch
    // *p右子树非空
    threadbithptr *q = p->rch; // 从*p的右子树开始找
    while (q->ltag == 0) q = q->lch; // 找右子树的最左下结点q = q->lch
    return q;
}

// 查找——在中序线索树中找结点*p的中序前驱
threadbithptr *Inorderprev(const threadbithptr *p) {
    if (p->ltag == 1) return p->lch; // 左子树空，前驱即为p->lch
    // *p左子树非空
    threadbithptr *q = p->lch; // 从*p的左子树开始找
    while (q->rtag == 0) q = q->rch; // 找左子树的最右下结点q = q->rch
    return q;
}

// 中序遍历的第一个结点和最后一个结点都指向根结点
// 遍历中序线索二叉树的解法一：基于中序后继查找算法
void TraverseInthread(const threadbithptr *p) {
    if (p != NULL) {
        while (p->ltag == 0) p = p->lch; // 找中序序列的开始结点
        do {
            visit(p->data);
            p = Inordernext(p); // 找*p的中序后继结点
        } while (p != NULL);
    }
}

// 遍历中序线索二叉树的解法二：T指向线索二叉树的头结点，头结点的lch指向根结点，
// 中序的最后一个结点指向头结点。每次判定结点的ltag和rtag
void InthreadTraverse(BiThrTree T) {
    threadbithptr *p = T->lch; // p指向二叉树真正的根结点
    while (p != T) {
        // 空树或遍历结束时，p = T
        while (p->ltag == 0) p = p->lch; // 找中序序列的开始结点
        visit(p->data); // 访问图中的结点a
        while (p->rtag == 1 && p->rch != T) {
            // p不是中序遍历的最后一个结点
            p = p->rch; // 右线索指向后继结点
            visit(p->data);
        }
        p = p->rch; // p存在右子树
    } // 重复以上过程，直到有线索指向头结点为止
}

// 中序线索化二叉树
threadbithptr *pre; // pre指向刚访问过的结点, 即pre是p的前驱
void InThreading(BiThrTree p) {
    if (p) {
        // 对非空二叉树进行中序线索化
        InThreading(p->lch); // 左子树线索化
        if (!p->lch) {
            // p结点无左子树，建前驱线索
            p->ltag = 1;
            p->lch = pre;
        }
        if (!pre->rch) {
            // pre结点无右子树，建后继线索
            pre->rtag = 1;
            pre->rch = p;
        }
        pre = p; // 保持pre指向p的前驱
        InThreading(p->rch); // 右子树线索化
    }
}

// 构建中序线索化二叉树（带头结点）
int InOrderThreading(BiThrTree *head, BiThrTree T) {
    // 中序遍历二叉树，并将其线索化，head指向头结点
    if (!((*head = (BiThrTree) malloc(sizeof(threadbithptr))))) return 0;
    (*head)->ltag = 0;
    (*head)->rtag = 1;
    (*head)->rch = *head; // 添加头结点，初始化指向自身
    if (!T) (*head)->lch = *head; // 二叉树空，指向自身
    else {
        // 修改头结点和遍历的最后一个结点
        (*head)->lch = T;
        pre = *head; // 初始pre指向头结点head
        InThreading(T); // 对二叉树进行中序线索化
        pre->rtag = 1;
        pre->rch = *head;
        (*head)->rch = pre; // 修改头结点和最后一个结点
        // 头结点head与最后一个结点pre 互链接
    }
    return 1;
}

// 中序线索二叉树的右插入算法；将结点R插入作为结点S的右孩子
void RINSERT(threadbithptr *S, threadbithptr *R) {
    if (S->rtag == 1) {
        // 右子树空
        R->ltag = 1;
        R->rtag = 1;
        R->rch = S->rch; // R的中序后继是原来S的后继
        R->lch = S; // R的中序前驱是S
        S->rtag = 0; // 修改S的右标识
        S->rch = R; // S的右孩子是R
    } else {
        // 右子树非空
        R->ltag = 1;
        R->lch = S; // R的中序前驱是S
        R->rch = S->rch; // R的右孩子是S原来的右孩子
        R->rtag = 0;
        S->rch = R; // S的右孩子是R
        threadbithptr *w = Inordernext(S); // 找S的中序后继
        w->lch = R; // w的中序前驱是R
    }
}
