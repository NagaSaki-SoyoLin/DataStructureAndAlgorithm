// 顺序表
#include <stdio.h>
#include <limits.h>
#define MAXSIZE 1000 // 数组容量
typedef int dataType; // 将数组定义为整型

typedef struct {
    dataType data[MAXSIZE]; // 数组域
    int last; // 线性表长域
} SeqList; // 结构体类型名

// 创建一个顺序表
void Create_SeqList(SeqList *L) {
    printf("\n n= ");
    scanf("%d", &L->last); // 线性表的数据个数

    for (int i = 0; i < L->last; i++) {
        printf("\n data= ");
        scanf("%d", &L->data[i]); // 输入数据
    }
}

// 顺序表的插入操作（算法）
int Insert_SeqList(SeqList *L, int i, dataType x) {
    i--; // 传入的i是顺序表标号，需转换为数组下标
    if (L->last == MAXSIZE) {
        printf("\n Error??\n");
        return -1;
    } // 表空间已满，不能插入
    if (i < 0 || i > L->last) {
        printf("\n Error??\n");
        return -1;
    } // 检查插入位置的正确性
    for (int j = L->last - 1; j >= i; j--) {
        L->data[j + 1] = L->data[j]; // 向后移动数据
    }
    L->data[i] = x; // 插入数据
    L->last++; // 线性表长度加1
    return 1; // 插入成功，返回
}

// 删除顺序表中的一个数据元素——算法
void Delete_SeqList(SeqList *L, int i) {
    i--; // 传入的i是顺序表标号，需转换为数组下标
    if (i < 0 || i > L->last - 1) printf("\n Not exist!");
    else {
        for (int j = i + 1; j <= L->last - 1; j++) {
            L->data[j - 1] = L->data[j]; // 向前移动数据
        }
        L->last--; // 线性表长度减1
    }
}

// 顺序表中查找一个数据元素
int Location_SeqList(const SeqList *L, dataType x) {
    int i = 0;
    while (i < L->last && L->data[i] != x) i++;
    if (i > L->last - 1) return -1;
    return i; // 返回的是存储位置
}

// 返回L中位置p的元素
dataType RETRIEVE(int p, SeqList L) {
    if (p < 1 || p > L.last) {
        printf("指定元素不存在");
        return INT_MAX;
    }
    return L.data[p - 1];
}

// 返回p的前驱位置
int PREVIOUS(int p, SeqList L) {
    if (p <= 1 || p > L.last) {
        printf("前驱元素不存在");
        return -1;
    }
    return p - 1;
}

// 返回p的后继位置
int NEXT(int p, SeqList L) {
    if (p < 1 || p >= L.last) {
        printf("后继元素不存在");
        return -1;
    }
    return p + 1;
}

// 置空表，并返回END(L)
int MAKENULL(SeqList *L) {
    L->last = 0;
    return L->last + 1;
}

// 返回表中第一个位置
int FIRST(SeqList L) {
    return 1;
}

// 返回表中最后一个位置
int END(SeqList L) {
    return L.last + 1;
}
