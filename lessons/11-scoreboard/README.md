# 11 · 期末综合大题：学生成绩管理（结构体 + 文件 + qsort）

数据流：`scores.txt` →读→ 数组 →算平均→ 排序 → 打印 + 写 `result.txt`

## 考点

- `struct` 数组 + 指针传参（数组在函数里退化成指针，`n` 要单独传）
- `fscanf` / `fprintf` + `fopen` 返回 `NULL` 的处理
- `qsort` 的比较函数：为什么参数是 `const void *`
- 字符串 `%31s` 截断保护

## 文件

| 文件 | 内容 |
|---|---|
| `student.h` | struct 定义 + 5 个函数原型 + include guard（只放**声明**）|
| `student.c` | 5 个函数的**实现** |
| `main.c` | 只有 `main`，不许改 |
| `scores.txt` | 输入数据：`id name s1 s2 s3` 一行一个 |
| `result.txt` | 生成的输出（已被 `.gitignore` 忽略）|

> 最开始是一个单文件 `students.c`，五个函数都留成 `TODO`；跑通后按「多文件工程」拆成了上面三个。原单文件已删除，内容全部保留在 `student.c` / `student.h`。

## 编译

```bash
# 一次性编译
gcc main.c student.c -o students -Wall -Wextra -fsanitize=address,undefined

# 或者分两步（考试里问「编译和链接的区别」的实操版）
gcc -c student.c -o student.o -Wall -Wextra
gcc -c main.c    -o main.o    -Wall -Wextra
gcc main.o student.o -o students
```

`main.c` 里用了 `qsort`，所以它自己 `#include <stdlib.h>` —— 头文件是「谁用谁包含」，不能指望别人的 `.h` 顺带给你。

## 期望输出

对齐可能因中文字宽略有出入，数值必须完全一致：

```
[读入] 6 个学生

 id  name         s1     s2     s3      avg
105  孙七     99.0   96.0  100.0    98.33
102  李四     92.0   88.0   95.0    91.67
101  张三     85.0   90.0   78.0    84.33
104  赵六     78.0   82.0   80.0    80.00
103  王五     60.0   55.0   70.0    61.67
106  周八     45.0   68.0   52.0    55.00

[前三名] 孙七 李四 张三
[已写出] result.txt
```

`result.txt`：

```
id,name,avg
105,孙七,98.33
102,李四,91.67
101,张三,84.33
104,赵六,80.00
103,王五,61.67
106,周八,55.00
```
