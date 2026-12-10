// ============================================================
// 期末综合大题：学生成绩管理（结构体 + 文件 + qsort）
//
// 数据流：scores.txt --读--> 数组 --算平均--> 排序 --> 打印 + 写 result.txt
//
// 考点：
//   · struct 数组 + 指针传参（数组在函数里退化成指针，n 要单独传）
//   · fscanf / fprintf + fopen 返回 NULL 的处理
//   · qsort 的比较函数：为什么参数是 const void *
//   · 字符串 %31s 截断保护
//
// 只有 main 不能改。五个函数按 ①②③④⑤ 的顺序写，写完跑：
//   gcc students.c -o students -Wall -Wextra -fsanitize=address,undefined
//   ./students
//
// 期望输出（对齐可能因中文字宽略有出入，数值必须完全一致）：
//   [读入] 6 个学生
//
//    id  name         s1     s2     s3      avg
//   105  孙七     99.0   96.0  100.0    98.33
//   102  李四     92.0   88.0   95.0    91.67
//   101  张三     85.0   90.0   78.0    84.33
//   104  赵六     78.0   82.0   80.0    80.00
//   103  王五     60.0   55.0   70.0    61.67
//   106  周八     45.0   68.0   52.0    55.00
//
//   [前三名] 孙七 李四 张三
//   [已写出] result.txt
//
// result.txt 内容：
//   id,name,avg
//   105,孙七,98.33
//   102,李四,91.67
//   ...
// ============================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int   id;
    char  name[32];
    float score[3];      // 三门课
    float avg;
} Student;

// ① 从 path 读数据到 buf，返回读到的个数；文件打不开返回 -1
//    文件一行的格式：101 张三 85 90 78
//    提示：fscanf(fp, "%d %31s %f %f %f", ...) —— 检查它返回 5 才算读到一整行
int load_students(const char *path, Student *buf, int max) {
    // TODO 1
    (void)path; (void)buf; (void)max;
    return 0;
}

// ② 算每个人的平均分，写回 s[i].avg
void calc_avg(Student *s, int n) {
    // TODO 2
    (void)s; (void)n;
}

// ③ qsort 的比较函数：按 avg 从大到小
//    返回 <0 表示 a 排在 b 前面 → 想降序就要让"大的"返回负数
int cmp_by_avg(const void *a, const void *b) {
    // TODO 3
    (void)a; (void)b;
    return 0;
}

// ④ 打印表头和每一行（格式照着文件头部的期望输出）
//    表头：printf("%3s  %-8s %6s %6s %6s %8s\n", ...)
void print_all(const Student *s, int n) {
    // TODO 4
    (void)s; (void)n;
}

// ⑤ 把结果写成 CSV，返回写出的行数；打不开返回 -1
//    提示：fprintf(fp, "%d,%s,%.2f\n", ...)
int save_report(const char *path, const Student *s, int n) {
    // TODO 5
    (void)path; (void)s; (void)n;
    return 0;
}

// ---------- 不要改 ----------
int main(void) {
    Student buf[MAX];

    int n = load_students("scores.txt", buf, MAX);
    if (n < 0) return 1;
    printf("[读入] %d 个学生\n\n", n);

    calc_avg(buf, n);
    qsort(buf, n, sizeof buf[0], cmp_by_avg);
    print_all(buf, n);

    printf("\n[前三名] ");
    for (int i = 0; i < n && i < 3; i++) printf("%s ", buf[i].name);
    printf("\n");

    save_report("result.txt", buf, n);
    printf("[已写出] result.txt\n");
    return 0;
}
