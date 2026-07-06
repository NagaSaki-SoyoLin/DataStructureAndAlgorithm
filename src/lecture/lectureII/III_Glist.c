// 广义表的存储结构
typedef enum { ATOM, LIST } ElemTag; // ATOM==0：原子，LIST==1：子表
typedef int AtomType;

// 广义表的头尾链表存储表示（表尾：除了第一个元素之外，其他元素组成的表）
typedef struct GLNode {
    ElemTag tag;

    union {
        AtomType atom; // 原子结点值域，AtomType由用户定义
        struct {
            struct GLNode *hp, *tp;
        } ptr;
    }; // 表结点指针域，hp和tp分别指向表头和表尾
} *Glist; // 广义表类型

// （子表分析法）扩展线性链表结构
typedef struct gLNode {
    ElemTag tag;

    union {
        AtomType atom; // 原子结点
        struct gLNode *hp; // 定义它的头指针
    };

    struct gLNode *tp; // 相当于线性链表中的next，指向下一个元素的结点
} *glist;
