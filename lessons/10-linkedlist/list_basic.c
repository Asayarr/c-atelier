// 第 10 课 · 链表（list_basic.c）
//
// 和数组的区别：链表每个节点单独 malloc，内存【不连续】。
// 每个节点里存一个 next 指针，靠它把散落的节点串起来。
//
// 和 C# 对照：
//   C# 的 LinkedList 你只管 AddLast，垃圾回收器管内存；
//   C 里每个节点都要自己 malloc、自己 free。
//
// 编译运行：
//   cd lessons/10-linkedlist
//   gcc -Wall -Wextra -g list_basic.c -o list_basic && ./list_basic

#include <stdio.h>
#include <stdlib.h>
typedef struct Node {          // ⚠️ 这个 Node 标签【不能删】！删了 struct Node* 就变成另一个类型了
    int data;
    struct Node *next;      // 这里写 struct Node*：此刻 Node 这个 typedef 名字还没生效
} Node;

// ---------- 已经写好的部分：看懂就行 ----------

// 造一个新节点（值 = value，next = NULL）
Node *create_node(int value) {
    Node *p = malloc(sizeof(Node));
    if (p == NULL) {                 // malloc 可能失败，永远要检查
        printf("内存分配失败\n");
        exit(1);
    }
    p->data = value;
    p->next = NULL;
    return p;
}

// 头插：新节点插到最前面 → O(1)
// 为什么要 Node **head？因为要改【外面的】head 指针本身（二级指针见第 9 课）
void push_front(Node **head, int value) {
    Node *p = create_node(value);
    p->next = *head;                 // 新节点指向原来的头
    *head = p;                       // head 移到新节点
}

// 遍历打印：和数组一样用 p = p->next 往后走
void print_list(Node *head) {
    printf("链表: ");
    for (Node *p = head; p != NULL; p = p->next) {
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

// 释放整条链表：必须先存下 next 再 free，否则 free 之后就读不到 next 了
void free_list(Node **head) {
    Node *p = *head;
    while (p != NULL) {
        Node *next = p->next;        // 先把下一个存起来
        free(p);                     // 再释放当前
        p = next;
    }
    *head = NULL;
}

// ---------- 你的作业：把下面两个函数写完 ----------

// 作业 1：尾插（把新节点插到链表最后）
// 提示：
//   - 空链表时，新节点就是 head 本身
//   - 非空时，要从 head 一路走到最后一个节点，让它的 next 指向新节点
//   - 记得把新节点的 next 设成 NULL
//   - 想清楚：这个函数需要 Node* 还是 Node**？
void push_back(Node **head, int value) {
    // TODO
    Node *pp = create_node(value);
    Node *p = *head;
    if (*head == NULL){
        *head = pp;
    }
    else{
        while (p->next != NULL){
            Node *next = p->next;
            p = next;
        }
        p->next = pp;
    } 
}

// 作业 2：返回链表长度（节点个数）
// 提示：套用 print_list 的遍历写法，只计数不打印
int list_len(Node *head) {
    // TODO
    int len = 0;
    for (Node *p = head; p != NULL; p = p->next)
    {
        len += 1;
    }
    return len;
}

// ---------- 测试 ----------

int main(void) {
    Node *head = NULL;               // 空链表 = 一个 NULL 指针

    push_front(&head, 1);            // 1
    push_front(&head, 2);            // 2 -> 1
    push_back(&head, 3);             // 2 -> 1 -> 3   ← 作业 1
    push_back(&head, 4);             // 2 -> 1 -> 3 -> 4
    print_list(head);

    printf("长度 = %d  （应该是 4）\n", list_len(head));   // ← 作业 2

    free_list(&head);
    printf("释放后 head = %p （应该是 (nil)）\n", (void *)head);
    return 0;
}

void reverse_list(Node **head){
    Node *prev = NULL;
    Node *cur = *head;              // ← Node** 要解一层
    while (cur != NULL)
    {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    *head = prev;
}