// 双向链表
#include <stdlib.h>
typedef int dataType;

typedef struct dnode {
    dataType data;
    struct dnode *prior, *next;
} dlinklist;

dlinklist *head;

// 插入操作算法——前插（将值为x的结点插入p结点之前）
void Dinsertbefore(dlinklist *p, dataType x) {
    dlinklist *s = (dlinklist *) malloc(sizeof(dlinklist));
    s->data = x;
    s->prior = p->prior;
    p->prior->next = s; // p的前驱结点的next域指向s
    s->next = p;
    p->prior = s;
}

// 删除当前结点
void Ddelete(dlinklist *p) {
    p->prior->next = p->next; // p的前驱结点的next域指向p的后继结点
    p->next->prior = p->prior; // p的后继结点的prior域指向p的前驱结点
    free(p);
}

//双向循环链表的结构与双向链表结构相同
//只是将表头元素的空prior域指向表尾
//同时将表尾的空next域指向表头结点
