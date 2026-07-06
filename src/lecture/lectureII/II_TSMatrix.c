// 稀疏矩阵的三元组顺序表存储
#define MAXSIZE 12500
typedef int ElemType;

typedef struct {
    int i, j; // 该非零元的行下标和列下标
    ElemType e; // 该非零元的值
} Triple; // 三元组类型

typedef struct {
    Triple data[MAXSIZE + 1]; // data[0]未用，可用来存储mu，nu，tu
    int mu, nu, tu; // 矩阵的行数、列数和非零元个数
} TSMatrix; // 稀疏矩阵类型

// 三元组顺序表转置传统算法（以行序为主序排列）
int TransposeSMatrix(TSMatrix M, TSMatrix *T) {
    // 思路1：按照T中三元组的存储次序依次在M中找到相应的三元组进行转置
    T->mu = M.nu;
    T->nu = M.mu;
    T->tu = M.tu;
    if (T->tu) {
        int q = 1; // T->data的索引，从第一个开始
        for (int col = 1; col <= M.nu; ++col) {
            // 原矩阵M的一列对应于转置矩阵T中的一行
            for (int p = 1; p <= M.tu; ++p) {
                // 逐个非零元素扫描
                if (M.data[p].j == col) {
                    // 找到M中第col列中的非零元素
                    T->data[q].i = M.data[p].j;
                    T->data[q].j = M.data[p].i;
                    T->data[q].e = M.data[p].e;
                    ++q;
                }
            }
        }
    }
    return 1;
}

// 三元组顺序表快速转置算法
int FastTransposeSMatrix(TSMatrix M, TSMatrix *T) {
    // 重排三元组之间的次序思路2：按照M中三元组的次序进行转置，并将转置后的三元组置入T中恰当的位置
    // 维护一个cpot数组（长度为M.nu），cpot[col]用以实时记录M中第col列中当前未转置的第一个非零元在T中的位置
    // 顺序扫描M中非零元，对于当前非零元，根据其列值从cpot获得该非零元在T中的位置，然后从M往T中赋值
    // 为了求得cpot的初始值，需要额外维护一个向量num（长度为M.nu），num[col]用以记录M中第col列中非零元的个数
    T->mu = M.nu;
    T->nu = M.mu;
    T->tu = M.tu;
    if (T->tu) {
        int cpot[M.nu], num[M.nu];
        for (int col = 1; col <= M.nu; ++col) num[col] = 0;
        for (int t = 1; t <= M.tu; ++t) ++num[M.data[t].j]; // 求M中每列非零元个数
        cpot[1] = 1; // M中的第一个非零元素也一定是T中第一个非零元素
        // cpot初始化：求M中第col列中第一个非零元在T中的序号
        for (int col = 2; col <= M.nu; ++col) cpot[col] = cpot[col - 1] + num[col - 1]; // cpot初始化
        for (int p = 1; p <= M.tu; ++p) {
            int col = M.data[p].j;
            int q = cpot[col];
            T->data[q].i = M.data[p].j;
            T->data[q].j = M.data[p].i;
            T->data[q].e = M.data[p].e; // M中第p个元素对应T中第q个
            ++cpot[col]; // 实时更新M中当前col列中第一个非零元的位置
        }
    }
    return 1;
}
