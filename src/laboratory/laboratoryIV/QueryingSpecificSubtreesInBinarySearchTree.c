// 二叉排序树的特定子树查询
#include <stdio.h>
#include <stdlib.h>

// 二叉链表存储二叉树
typedef struct node {
    int data; // 数据域
    struct node *lch, *rch; // 左指针域，右指针域
} BiTNode, *BiTree;

// 插入操作
void insert(BiTree *T, int x) {
    if (*T == NULL) {
        *T = (BiTNode *) malloc(sizeof(BiTNode));
        (*T)->data = x;
        (*T)->lch = (*T)->rch = NULL;
        return;
    }

    if (x < (*T)->data) insert(&(*T)->lch, x);
    else if (x > (*T)->data) insert(&(*T)->rch, x);
}

// 删除操作
void delete(BiTree *T, int x) {
    if (*T == NULL) return;
    if (x < (*T)->data) delete(&(*T)->lch, x);
    else if (x > (*T)->data) delete(&(*T)->rch, x);
    else {
        if ((*T)->lch == NULL && (*T)->rch == NULL) {
            free(*T);
            *T = NULL;
        } else if ((*T)->lch == NULL || (*T)->rch == NULL) {
            BiTNode *temp = *T;
            *T = (*T)->lch ? (*T)->lch : (*T)->rch;
            free(temp);
        } else {
            BiTNode *temp = (*T)->rch;
            while (temp->lch) temp = temp->lch;
            (*T)->data = temp->data;
            delete(&(*T)->rch, temp->data);
        }
    }
}

// 查询操作
int query(BiTree T, int L, int R, int *ans) {
    if (T == NULL) return 0;
    if (T->data > R) return query(T->lch, L, R, ans);
    if (T->data < L) return query(T->rch, L, R, ans);
    *ans = T->data;
    return 1;
}

int main() {
    BiTree T = NULL; // 二叉排序空树
    int N; // 操作的总次数
    scanf("%d", &N);

    while (N--) {
        char c;
        scanf(" %c", &c);
        if (c == 'I') {
            int x;
            scanf("%d", &x);
            insert(&T, x);
        } else if (c == 'D') {
            int x;
            scanf("%d", &x);
            delete(&T, x);
        } else {
            int L, R, ans;
            scanf("%d %d", &L, &R);
            if (query(T, L, R, &ans))
                printf("%d", ans);
            printf("\n");
        }
    }

    return 0;
}