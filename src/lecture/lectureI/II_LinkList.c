// 线性链表
#include <stdio.h>
#include <stdlib.h>
typedef char DataType;

typedef struct node {
    DataType data; // 数据域
    struct node *next; // 指针域
} ListNode, *LinkList;

// 建空线性链表
LinkList create_head() {
    LinkList head = (LinkList) malloc(sizeof(ListNode));
    // 作用是由系统生成一个LinkList型的结点，将该节点的起始位置赋给指针变量head
    head->next = NULL;
    return head; // head指向的是头结点
}

// 建立单链表——头插法
LinkList Createlist() {
    char ch;
    LinkList head = (LinkList) malloc(sizeof(ListNode));
    head->next = NULL;
    while ((ch = getchar()) != '\n') {
        ListNode *s = (ListNode *) malloc(sizeof(ListNode));
        s->data = ch;
        s->next = head;
        head = s;
    }
    return head;
}

// 建立单链表——尾插法建立单链表
LinkList creater() {
    // 不带头结点的尾插法建立单链表
    DataType ch;
    LinkList head = NULL;
    ListNode *r = NULL;
    while ((ch = getchar()) != '\n') {
        ListNode *p = (ListNode *) malloc(sizeof(ListNode));
        p->data = ch;
        p->next = NULL;
        if (head == NULL) {
            // 空表
            head = p;
            r = head;
        } else if (r) {
            r->next = p;
            r = p; // r为表尾指针
        }
    }
    return head;
}

// 建立单链表——尾插法建立单链表
LinkList createlist(void) {
    // 带头结点的尾插法建立单链表
    LinkList head = (LinkList) malloc(sizeof(ListNode));
    DataType ch;
    ListNode *r = head;
    while ((ch = getchar()) != '\n') {
        ListNode *s = (ListNode *) malloc(sizeof(ListNode));
        s->data = ch;
        r->next = s;
        r = s;
    }
    r->next = NULL;
    return head;
}

// 单链表的查找——按序号查找
ListNode *GetNode(LinkList head, int i) {
    int j = 0;
    ListNode *p = head;
    while (p->next && j < i) {
        p = p->next;
        j++;
    }
    if (i == j) return p;
    return NULL;
}

// 单链表的查找——按值查找（方法1）
ListNode *Locate(LinkList head, DataType key) {
    ListNode *p = head->next;
    while (p != NULL && p->data != key) p = p->next;
    return p;
}

// 单链表的查找——按值查找（方法2）
ListNode *LOCATE(DataType x, LinkList L) {
    ListNode *p = L;
    while (p->next != NULL) {
        if (p->next->data == x) return p;
        p = p->next;
    }
    return p;
}

// 单链表的查找——查找结点p的后继结点
ListNode *NEXT(const ListNode *p, LinkList L) {
    ListNode *q = NULL;
    if (p->next == NULL) printf("不存在后继元素");
    else q = p->next;
    return q;
} // 这里注意是结点p，而不是位置

// 单链表的查找——查找结点p的前驱结点
ListNode *PREVIOUS(const ListNode *p, LinkList L) {
    ListNode *q = NULL;
    // L->next是为第一个元素
    if (p == L->next) printf("不存在前驱元素");
    else {
        q = L; // 顺着表头往下走
        while (q->next != p) q = q->next;
    } // 没有指向前驱的指针，所以要从头开始
    return q;
}

// 单链表的查找——查找表尾结点
ListNode *END(LinkList L) {
    ListNode *q = L;
    while (q->next != NULL) q = q->next;
    return q;
}

// 单链表的查找——查找表头结点
ListNode *FIRST(LinkList L) {
    return L;
}

// 单链表插入操作——按位置插入结点
void Insertlist(LinkList head, DataType x, int i) {
    ListNode *p = GetNode(head, i - 1); // 得到(i-1)位置的结点
    if (p == NULL) printf("position error");
    else {
        ListNode *s = (ListNode *) malloc(sizeof(ListNode));
        s->data = x;
        s->next = p->next;
        p->next = s;
    }
}

// 单链表的删除——删除后继结点
void Deleteafter(ListNode *p) {
    ListNode *q = p->next;
    if (q == NULL) printf("position error");
    else {
        p->next = q->next;
        free(q);
    }
}

// 单链表的删除——删除指定位置结点（方法1）
void Deletelist(LinkList head, int i) {
    ListNode *p = GetNode(head, i - 1);
    if (p == NULL || p->next == NULL) printf("position error");
    else {
        ListNode *r = p->next;
        p->next = r->next;
        free(r);
    }
}

// 单链表的删除——删除指定位置结点（方法2）
void deletelist(LinkList head, int i) {
    ListNode *p = GetNode(head, i - 1);
    if (p != NULL && p->next != NULL) Deleteafter(p);
    else printf("error");
}

// 遍历顺序链表
void VISITE(LinkList L) {
    ListNode *p = L->next;
    while (p != NULL) {
        printf("%c ", p->data);
        p = p->next;
    }
}

// 两个有序链表的合并
void mergelist(const LinkList *la, const LinkList *lb, LinkList *lc) {
    LinkList pa = (*la)->next, pb = (*lb)->next, rc = NULL;
    *lc = rc = *la; // 用la的头结点作为lc的头结点
    while (pa != NULL && pb != NULL) {
        if (pa->data <= pb->data) {
            rc->next = pa;
            rc = pa; // rc走到pa指向的结点
            pa = pa->next; // pa往下走
        } else {
            rc->next = pb;
            rc = pb;
            pb = pb->next;
        }
    }
    // 如果指针的下一个地址是pa的话就赋值给pa，否则赋值给pb
    // 即剩下的表结点连在rc的后面
    rc->next = pa != NULL ? pa : pb;
}

// 循环链表的操作和线性链表基本一致
// 不同的是判断表尾的条件不同
// 查找：在循环链表中查找值为x的结点的算法
LinkList locatenode(LinkList L, DataType x) {
    LinkList head = L;
    ListNode *p = L->next; // 带头结点，设定一个当前指针
    while (p->next != head && p->data != x) p = p->next; // 注意表尾条件
    return p;
}
