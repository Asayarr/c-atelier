// 第 12 课 · 链表进阶（list_reverse.c）
//
// 三个必会操作，考试和面试都爱考：
//   1. 反转整条链表（最经典的指针题）
//   2. 按值删除节点
//   3. 快慢指针找中点（顺带判环）
//
// 编译运行：
//   cd lessons/10-linkedlist
//   gcc -Wall -Wextra -g list_reverse.c -o list_reverse && ./list_reverse

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *create_node(int value) {
    Node *p = malloc(sizeof(Node));
    if (p == NULL) { exit(1); }
    p->data = value;
    p->next = NULL;
    return p;
}

void push_back(Node **head, int value) {
    Node *p = create_node(value);
    if (*head == NULL) { *head = p; return; }
    Node *cur = *head;
    while (cur->next != NULL) { cur = cur->next; }
    cur->next = p;
}

void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = p->next) {
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

int list_len(Node *head) {
    int n = 0;
    for (Node *p = head; p != NULL; p = p->next) { n++; }
    return n;
}

void free_list(Node **head) {
    Node *p = *head;
    while (p != NULL) {
        Node *next = p->next;
        free(p);
        p = next;
    }
    *head = NULL;
}

// ============================================================
// 作业 1：反转链表
//
// 1 -> 2 -> 3 -> NULL   变成   3 -> 2 -> 1 -> NULL
//
// 核心技巧：三个指针一起往前挪
//
//   初始：
//      prev = NULL      cur = head      next = cur->next
//      NULL             [1] -> [2] -> [3] -> NULL
//
//   每一步（4 个动作，顺序不能乱）：
//      ① next = cur->next     先把下一个存下来（不然改完就找不到了）
//      ② cur->next = prev     把当前节点掉头
//      ③ prev = cur           prev 前进
//      ④ cur = next           cur 前进
//
//   走完一遍后：prev 就是新的头，cur 是 NULL
//
// 因为要改外面的 head，所以参数是 Node**（和 push_front 同理）
// ============================================================
void reverse_list(Node **head) {
    // TODO: 按上面 ①②③④ 写
    Node *cur = *head;
    Node *prev = NULL;
    while (cur != NULL)
    {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    *head = prev;
    (void)head;
}

// ============================================================
// 作业 2：按值删除【所有】值等于 value 的节点
//
//   delete_value(&head, 2) 在  1 -> 2 -> 2 -> 3 -> NULL 上
//   结果： 1 -> 3 -> NULL，返回值 = 删掉的个数
//
// 两个难点：
//   ① 要删的节点在【头部】时，没有 prev 可以改 → 得单独处理，
//      而且可能连续删好几个头（while，不是 if）
//   ② 中间/尾部：需要 prev 指针，让 prev->next = cur->next
//
// 关键：删之前先存 next，free 之后不能再用 cur->next
// ============================================================
int delete_value(Node **head, int value) {
    // TODO
    if (head == NULL || *head == NULL)
        return 0;

    int deleted = 0;
    while (*head != NULL && (*head)->data == value)
    {
        Node *dead = *head;
        *head = dead->next;
        free(dead);
        deleted++;
    }

    Node *prev = *head;
    while (prev != NULL && prev->next != NULL)
    {
        if (prev->next->data == value)
        {
            Node *dead = prev->next;
            prev->next = dead->next; // 跨过去
            free(dead);
            deleted++;
            // 删完 prev 不动：下一个节点可能也要删
        }
        else
        {
            prev = prev->next; // 没删才前进
        }
    }
    return deleted;

}

// ============================================================
// 作业 3：快慢指针找中点
//
//   1 -> 2 -> 3 -> 4 -> 5  → 返回 3 的指针
//   1 -> 2 -> 3 -> 4      → 返回 2 或 3 都算对（偶数个时约定不一）
//
// 技巧：slow 每次走 1 步，fast 每次走 2 步。
//       fast 到末尾时，slow 正好在中间。
//       这就是"快慢指针"，判环、找倒数第 k 个也都用它。
// ============================================================
Node *find_middle(Node *head) {
    // TODO
    Node *fast = head;
    Node *slow = head;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}


// ---------- 测试（不要改）----------

int main(void) {
    Node *head = NULL;
    for (int i = 1; i <= 5; i++) { push_back(&head, i); }

    printf("[原链表]  "); print_list(head);

    // 作业 3
    Node *mid = find_middle(head);
    printf("[中点]    %d  （5 个节点，应该是 3）\n", mid ? mid->data : -1);

    // 作业 1
    reverse_list(&head);
    printf("[反转后]  "); print_list(head);
    printf("          应该是 5 -> 4 -> 3 -> 2 -> 1 -> NULL\n");
    reverse_list(&head);                 // 再反一次，变回来
    printf("[再反转]  "); print_list(head);

    // 作业 2
    push_back(&head, 3);
    printf("\n[加个 3]  "); print_list(head);
    int n = delete_value(&head, 3);
    printf("[删 3]    删掉了 %d 个，剩下 ", n); print_list(head);
    printf("          应该是 删掉了 2 个，剩下 1 -> 2 -> 4 -> 5 -> NULL\n");

    n = delete_value(&head, 1);          // 删头
    printf("[删头 1]  删掉了 %d 个，剩下 ", n); print_list(head);
    n = delete_value(&head, 99);         // 不存在的值
    printf("[删 99]   删掉了 %d 个（应该是 0）\n", n);

    printf("[长度]    %d\n", list_len(head));
    free_list(&head);
    return 0;
}