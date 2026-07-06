//线性结构：图书管理系统
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义图书信息结构体
typedef struct {
    char bookId[20]; // 书号
    char title[100]; // 书名
    char author[50]; // 作者
    int stock; // 库存数量
} Book;

// 定义链表节点结构体
typedef struct Node {
    Book book;
    struct Node *next;
} Node;

// 创建新节点
Node *CreateNode(Book book) {
    Node *p = (Node *) malloc(sizeof(Node));
    p->book = book;
    p->next = NULL;
    return p;
}

// 在链表尾部插入图书信息
void InsertBook(Node **head, Book book) {
    Node *p = CreateNode(book);
    if (*head == NULL) *head = p;
    else {
        Node *tail = *head;
        while (tail->next != NULL) tail = tail->next;
        tail->next = p;
    }
}

// 根据书号删除图书信息
int DeleteBook(Node **head, char bookId[]) {
    Node *p = *head, *prev = NULL;
    while (p != NULL && strcmp(p->book.bookId, bookId) != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return 0;
    if (prev == NULL) *head = p->next;
    else prev->next = p->next;
    printf("图书%s删除成功!\n", p->book.bookId);
    free(p);
    return 1;
}

// 根据书号修改图书库存数量
int UpdateStock(Node *head, char bookId[], int newStock) {
    Node *p = head;
    while (p != NULL && strcmp(p->book.bookId, bookId) != 0) p = p->next;
    if (p == NULL) return 0;
    p->book.stock = newStock;
    printf("图书%s的库存数量已修改为%d!\n", p->book.bookId, p->book.stock);
    return 1;
}

// 根据书号查找图书信息
Node *FindBook(Node *head, char bookId[]) {
    Node *p = head;
    while (p != NULL && strcmp(p->book.bookId, bookId) != 0) p = p->next;
    if (p != NULL) {
        printf("查找的图书信息:\n");
        printf("书号:%s,", p->book.bookId);
        printf("书名:%s,", p->book.title);
        printf("作者:%s,", p->book.author);
        printf("库存:%d\n", p->book.stock);
    }
    return p;
}

// 遍历并输出所有图书信息
void TraverseList(Node *head) {
    Node *p = head;
    printf("图书列表:\n");
    while (p != NULL) {
        printf("书号:%s,", p->book.bookId);
        printf("书名:%s,", p->book.title);
        printf("作者:%s,", p->book.author);
        printf("库存:%d\n", p->book.stock);
        p = p->next;
    }
}

// 主函数
int main() {
    Node *head = NULL; // 链表头节点
    char bookId_find[4], bookId_update[4], bookId_delete[4];
    int num;
    scanf("%s", bookId_find);
    scanf("%s", bookId_update);
    scanf("%d", &num);
    scanf("%s", bookId_delete);

    // 添加图书信息
    Book book1 = {"001", "C程序设计", "谭浩强", 10};
    Book book2 = {"002", "数据结构", "严蔚敏", 5};
    Book book3 = {"003", "算法导论", "Thomas H. Cormen", 3};
    InsertBook(&head, book1);
    InsertBook(&head, book2);
    InsertBook(&head, book3);

    // 查找图书信息
    FindBook(head, bookId_find);

    // 修改图书库存数量
    UpdateStock(head, bookId_update, num);

    // 删除图书信息
    DeleteBook(&head, bookId_delete);

    // 遍历输出图书列表
    TraverseList(head);

    return 0;
}
