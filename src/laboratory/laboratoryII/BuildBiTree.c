// 树型结构：根据前序与中序遍历序列构造二叉树
#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE 100 // 最大队列长度

typedef struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    TreeNode data[MAXSIZE];
    int front;
    int rear;
} Queue;

// 队列初始化
void InitQueue(Queue *Q) {
    Q->front = Q->rear = 0;
}

// 入队列
int EnQueue(Queue *Q, TreeNode e) {
    if ((Q->rear + 1) % MAXSIZE == Q->front) return 0;
    Q->data[Q->rear] = e;
    Q->rear = (Q->rear + 1) % MAXSIZE;
    return 1;
}

// 出队列
int DeQueue(Queue *Q, TreeNode *e) {
    if (Q->front == Q->rear) return 0;
    *e = Q->data[Q->front];
    Q->front = (Q->front + 1) % MAXSIZE;
    return 1;
}

// 队列判空
int QueueEmpty(Queue Q) {
    return Q.front == Q.rear;
}

void build(int *preorder, int *inorder, TreeNode *root, int rootPreId, int inL, int inR) {
    // inL 和 inR 是中序遍历序列的起止位置，rootPreId 是前序遍历序列中根结点的位置
    if (root == NULL) return;
    root->val = preorder[rootPreId];

    int rootInId = -1;
    for (int i = inL; i <= inR; i++) {
        if (inorder[i] == root->val) {
            rootInId = i;
            break;
        }
    }

    if (inL <= rootInId - 1) {
        TreeNode *left = (TreeNode *) malloc(sizeof(TreeNode));
        root->left = left;
        // 根结点在前序遍历序列中的位置是 rootPreId + 1，中序遍历序列中的起止位置是 inL 到 rootInId - 1
        build(preorder, inorder, left, rootPreId + 1, inL, rootInId - 1);
    } else root->left = NULL; // 如果inL > rootInId - 1，说明左子树为空

    if (rootInId + 1 <= inR) {
        TreeNode *right = (TreeNode *) malloc(sizeof(TreeNode));
        root->right = right;
        // 根结点在前序遍历序列中的位置是 rootPreId + (rootInId - inL + 1)，中序遍历序列中的起止位置是 rootInId + 1 到 inR
        build(preorder, inorder, right, rootPreId + (rootInId - inL + 1), rootInId + 1, inR);
    } else root->right = NULL; // 如果rootInId + 1 > inR，说明右子树为空
}

TreeNode *buildTree(int *preorder, int preorderSize, int *inorder, int inorderSize) {
    if (preorder == NULL || inorder == NULL) return NULL;
    TreeNode *root = (TreeNode *) malloc(sizeof(TreeNode));
    build(preorder, inorder, root, 0, 0, inorderSize - 1);
    return root;
}

void printTree(const TreeNode *root) {
    if (root == NULL) {
        printf("null ");
        return;
    }

    Queue Q;
    InitQueue(&Q);
    EnQueue(&Q, *root);
    TreeNode p;

    while (!QueueEmpty(Q)) {
        DeQueue(&Q, &p);
        if (p.val == -1) {
            printf("null ");
            continue;
        }

        printf("%d ", p.val);
        if (p.left == NULL) {
            TreeNode *left = (TreeNode *) malloc(sizeof(TreeNode));
            left->val = -1;
            p.left = left;
        }
        if (p.right == NULL) {
            TreeNode *right = (TreeNode *) malloc(sizeof(TreeNode));
            right->val = -1;
            p.right = right;
        }

        EnQueue(&Q, *p.left);
        EnQueue(&Q, *p.right);
    }
}

int main() {
    int preorderSize;
    scanf("%d", &preorderSize);
    int *preorder = (int *) malloc(preorderSize * sizeof(int));
    for (int i = 0; i < preorderSize; i++) {
        scanf("%d", &preorder[i]);
    }

    int inorderSize = preorderSize;
    int *inorder = (int *) malloc(inorderSize * sizeof(int));
    for (int i = 0; i < inorderSize; i++) {
        scanf("%d", &inorder[i]);
    }

    TreeNode *root = buildTree(preorder, preorderSize, inorder, inorderSize);
    printTree(root);

    free(preorder);
    free(inorder);

    return 0;
}
