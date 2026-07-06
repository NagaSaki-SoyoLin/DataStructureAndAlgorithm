// 树型结构：二叉搜索树染色
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val, type;
    struct TreeNode *left;
    struct TreeNode *right;
};

/******************* 染色 *******************/
void dyeColor(struct TreeNode *root, int type, int L, int R) {
    if (root == NULL) return;
    if (L <= root->val && root->val <= R) {
        root->type = type;
        dyeColor(root->left, type, L, R);
        dyeColor(root->right, type, L, R);
    } else if (root->val < L) dyeColor(root->right, type, L, R);
    else dyeColor(root->left, type, L, R);
}

int redCount(const struct TreeNode *root) {
    if (root == NULL) return 0;
    int add = root->type == 1 ? 1 : 0;
    return redCount(root->left) + redCount(root->right) + add;
}

void getNumber(struct TreeNode *root, int **ops, int opsSize) {
    for (int i = 0; i < opsSize; i++) {
        dyeColor(root, ops[i][0], ops[i][1], ops[i][2]);
    }
    printf("%d", redCount(root));
}

/*****************************************************/

/******************* 读取数据 *******************/
struct TreeNode *newTreeNode(int val) {
    struct TreeNode *node = (struct TreeNode *) malloc(sizeof(struct TreeNode));
    node->val = val;
    node->type = 0;
    node->left = node->right = NULL;
    return node;
}

struct TreeNode *constructTree(int size) {
    if (size == 0)
        return NULL;

    struct TreeNode **nodes = (struct TreeNode **) malloc(size * sizeof(struct TreeNode *));
    for (int i = 0; i < size; i++) {
        int val;
        scanf("%d", &val);
        if (val == -1) {
            nodes[i] = NULL;
        } else {
            nodes[i] = newTreeNode(val);
        }
    }

    for (int i = 0, j = 1; j < size; i++) {
        if (nodes[i] != NULL) {
            if (j < size)
                nodes[i]->left = nodes[j++];
            if (j < size)
                nodes[i]->right = nodes[j++];
        }
    }

    struct TreeNode *root = nodes[0];
    free(nodes);
    return root;
}

void readOps(int ***ops, int *opsSize) {
    scanf("%d", opsSize);

    *ops = (int **) malloc(*opsSize * sizeof(int *));
    while (getchar() != '[') {
    }
    for (int i = 0; i < *opsSize; i++) {
        (*ops)[i] = (int *) malloc(3 * sizeof(int));
        while (getchar() != '[') {
        }
        for (int j = 0; j < 3; j++) {
            scanf("%d", &((*ops)[i][j]));
        }
        while (getchar() != ']') {
        }
    }
}

/*****************************************************/

int main() {
    int nodeSize;
    scanf("%d", &nodeSize);
    struct TreeNode *root = constructTree(nodeSize);
    int **ops, opsSize;
    readOps(&ops, &opsSize);
    getNumber(root, ops, opsSize);

    return 0;
}
