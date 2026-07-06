// 数组的顺序存储类型实现
// #include <stdarg.h>
// 标准头文件,提供宏va_start、va_arg和va_end用于存放变长参数表
#define MAX_ARRAY_DIM 8 // 数组维数的最大值

typedef int ElemType;

typedef struct {
    ElemType *base; // 数组元素基址，初始化时分配
    int dim; // 数组维数
    int *bounds; // 数组维界（各维长度）基址
    int *constants; // 数组映像函数常量基址
} Array;
