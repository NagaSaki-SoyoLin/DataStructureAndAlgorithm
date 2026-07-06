// 排序算法存储结构

#ifndef HITSZDATASTRUCTUREALGORITHM_I_SORTSTRUCT_H
#define HITSZDATASTRUCTUREALGORITHM_I_SORTSTRUCT_H

#define MAXSIZE  1000 // 待排顺序表最大长度
typedef int KeyType; // 关键字类型为整数类型
typedef char InfoType; // 其它数据为字符类型
typedef struct {
    KeyType key; // 关键字项
    InfoType otherinfo; // 其它数据项
} RcdType; // 记录类型
typedef struct {
    RcdType r[MAXSIZE + 1]; // r[0]闲置
    int length; // 顺序表长度
} SqList; // 顺序表类型

#endif //HITSZDATASTRUCTUREALGORITHM_I_SORTSTRUCT_H
