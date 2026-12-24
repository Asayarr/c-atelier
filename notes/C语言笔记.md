# C 语言学习笔记

> 基于 C# 基础快速上手 C —— 整理自第 1~12 课
> 考试向速查另见 `八股文.md`

---

## 目录

**第 1 部分 · 语言基础**

1. [环境与工具链](#1-环境与工具链)
2. [程序结构](#2-程序结构)
3. [基本数据类型](#3-基本数据类型)
4. [运算符与类型转换](#4-运算符与类型转换)
5. [输入输出 printf / scanf](#5-输入输出-printf--scanf)
6. [控制流](#6-控制流)
7. [循环与表达式陷阱](#7-循环与表达式陷阱)
8. [函数](#8-函数)

**第 2 部分 · 指针与数据组织**

9. [指针（核心）](#9-指针核心)
10. [数组](#10-数组)
11. [字符串](#11-字符串)
12. [指针进阶](#12-指针进阶)
13. [结构体 struct](#13-结构体-struct)
14. [动态内存 malloc / free](#14-动态内存-malloc--free)
15. [链表](#15-链表)

**第 3 部分 · 工程、库与调试**

16. [多文件编译与头文件](#16-多文件编译与头文件)
17. [文件读写](#17-文件读写)
18. [常用库函数速查](#18-常用库函数速查)
19. [调试与常见崩溃](#19-调试与常见崩溃)

**第 4 部分 · 复习与速查**

20. [常见坑总结](#20-常见坑总结)
21. [C# → C 对照表](#21-c--c-对照表)
22. [考试题型与程序题模板](#22-考试题型与程序题模板)

---

# 第 1 部分 · 语言基础

## 1. 环境与工具链

### 工具是分开的（不像 Visual Studio 全包）

| 工具 | 作用 | C# 对应 |
|------|------|---------|
| 编辑器（VS Code / nano / micro） | 写代码 | 编辑窗口 |
| **gcc** | 编译 | `dotnet build` / `csc` |
| ld | 链接（gcc 自动调用） | — |
| gdb | 调试 | 调试器 |
| make / cmake | 构建 | MSBuild |

### 编译运行三步

```bash
cd ~/c-learning
gcc 文件.c -o 输出名 -Wall -Wextra
./输出名
```

- `-Wall -Wextra`：打开警告。**C 编译器很宽容，警告是重要的 bug 信号，务必看**
- 不加 `-o` 默认生成 `a.out`
- 编译成功=**无输出**（没消息就是好消息）

### 多文件编译

```bash
gcc main.c myutils.c -o app -Wall -Wextra        # 一步到位
# 或分步（更接近真实项目）
gcc -c main.c -o main.o -Wall -Wextra            # 只编译，生成 .o
gcc -c myutils.c -o myutils.o -Wall -Wextra
gcc main.o myutils.o -o app                      # 链接
```

---

## 2. 程序结构

```c
#include <stdio.h>          // 预处理：把头文件内容"粘贴"到这

int add(int a, int b) {     // 自定义函数（C 没有类，函数都在顶层）
    return a + b;
}

int main(void) {            // 入口，必须有且只有一个
    printf("%d\n", add(1, 2));
    return 0;               // 0 = 成功；非 0 = 失败
}
```

- **C 没有类、没有命名空间、没有方法**，只有"一堆函数 + 一个 main"
- `#include` 是**预处理指令**：把目标文件**原封不动复制粘贴**到这一行
  - `#include <stdio.h>`：尖括号 = 系统头文件
  - `#include "myutils.h"`：双引号 = 自己的头文件（先找当前目录）
- `printf` 靠 `<stdio.h>` 里的**声明**；**实现**在标准库里，链接时接上
- `main` 返回值是**退出码**，shell 用 `echo $?` 读取（0 成功，非 0 失败）
- 合法写法只有 `int main(void)` 或 `int main(int argc, char *argv[])`
  - 别写 `void main`（非标准，gcc 会警告 `-Wmain`）
- C99 起不写 `return` 会隐式返回 0，但**建议显式写**

---

## 3. 基本数据类型

| 类型 | C# 对应 | 本机大小 | printf | scanf |
|------|---------|---------|--------|-------|
| `char` | `byte`/`sbyte` | 1 字节 | `%c` | `%c` |
| `short` | `short` | 2 字节 | `%d` | `%hd` |
| `int` | `int` | 4 字节 | `%d` | `%d` |
| `unsigned int` | `uint` | 4 字节 | `%u` | `%u` |
| `long` | `long` | **8 字节**（Linux）/ 4（Windows）| `%ld` | `%ld` |
| `long long` | `long` | 8 字节 | `%lld` | `%lld` |
| `float` | `float` | 4 字节 | `%f` | `%f` |
| `double` | `double` | 8 字节 | `%f` | `%lf` |
| `size_t` | — | 8 字节 | `%zu` | — |
| 指针 `void*` | — | 8 字节 | `%p` | — |

要点：
- **`int` 的大小不保证**（标准只说 ≥16 位）。`long` 在 Linux 是 8、Windows 是 4——这就是坑
- 用 `sizeof(类型/变量)` 查询（是**运算符**不是函数），结果类型是 `size_t`，打印用 `%zu`
- **没有 `bool`**：用 `int`，0 假、非 0 真（C99 有 `<stdbool.h>` 但少用）
- **`char` 是 1 字节整数**：`char c = 'A';` 等价于 `char c = 65;`
- **`char` 用单引号 `'A'`；双引号 `"A"` 是字符串，两者不同**
- 默认有符号，等价于 `signed int`；`unsigned` 前缀表示非负
- ⚠️ 局部变量**不初始化就是垃圾值**（不是 C# 的默认 0），**永远要初始化**
- ⚠️ **整数溢出**：`int b = 2147483647; b = b + 1;` → 变成 `-2147483648`，**不报错**

---

## 4. 运算符与类型转换

和 C# 基本一致：`+ - * / % ++ --`、`== != < > <= >=`、`&& || !`、`+= -=` 等。

注意：
- **整数除法会截断**：`10 / 3` = `3`（不是 3.33）
- **整数取模**：`10 % 3` = `1`
- **除以零**：整数 `a / 0` 直接崩溃（不是异常！）
- 隐式转换：小范围→大范围安全（`int`→`double`）
- 显式强转：`(int)3.9` = `3`（直接砍小数，**不四舍五入**）
- ⚠️ 有符号和无符号混用会有诡异行为，尽量别混

---

## 5. 输入输出 printf / scanf

### 格式串是"模板"

`printf` 第一个参数是**输出模板**：普通字符原样打印，`%` 占位符被替换。

```c
printf("成绩：%d 分\n", 95);     // 输出：成绩：95 分（并换行）
```

### 转义字符

| 转义 | 含义 |
|------|------|
| `\n` | 换行 |
| `\t` | 制表符 |
| `\\` | 反斜杠 |
| `\0` | 空字符 NUL（ASCII 0）|

### 常用格式符

```c
printf("%d\n", 42);           // 整数
printf("%.2f\n", 3.14159);    // 浮点，保留2位 → 3.14
printf("%c\n", 'A');          // 字符
printf("%s\n", "hello");      // 字符串
printf("%5d\n", 42);          // 宽度5右对齐 → "   42"
printf("%p\n", (void*)p);     // 地址
printf("%zu\n", sizeof(int)); // size_t
```

⚠️ **`printf` 第一个参数必须是格式串，不能直接传变量**：
```c
printf(a);          // ❌ 错！
printf("%d\n", a);  // ✅ 对
```
占位符的**个数和类型必须和后面变量匹配**，否则输出乱码或崩溃。

### scanf 读输入

```c
int age;
printf("请输入年龄：");
scanf("%d", &age);           // ← 注意 &！
```

⚠️ **关键规则**：
1. **`scanf` 的格式串只能放格式符，不能写提示文字！**
   
   ```c
   scanf("请输入名字%s", name);  // 会去输入里匹配这些中文，失败
   printf("请输入名字：");       // 提示归 printf
   scanf("%s", name);
   ```
2. **读普通变量要加 `&`（取地址符）**，告诉 scanf 变量住哪
   
   - 读数组/字符串**不用** `&`（因为它本身就是地址）
3. 会跳过空格/换行；`%s` **遇到空格就停**
4. `scanf` **返回成功读到的个数**，可用来判断输入是否合法：
   ```c
   if (scanf("%d", &age) != 1) { /* 输入非法 */ }
   ```

### `%19s`：在 scanf 和 printf 里含义不同

| 场合 | 含义 | 例子 |
|------|------|------|
| `scanf` | **最多读 19 个字符**（防溢出）| `char name[20]; scanf("%19s", name);` |
| `printf` | **最小宽度 19、右对齐**（排版）| `printf("%19s\n", s);`（加 `-` 变左对齐）|

> `char buf[20]` 配 `%19s`：留 1 格给结尾的 `\0`。

### 地址 vs 值 对照卡（超实用）

| | 要什么 | 普通变量 | 数组名 / `char[]` | 结构体成员 |
|---|---|---|---|---|
| `printf`（输出）| **值** | `x` | `arr` | `s.age` |
| `scanf`（输入）| **地址** | `&x` | `arr`（数组名已是地址）| `&s.age` |

一句话：`scanf` 里"单个变量/成员"都加 `&`，只有"数组/字符串"不加。

---

## 6. 控制流

和 C# 几乎一样，可直接迁移：

```c
if (x > 0) { ... } else if (x == 0) { ... } else { ... }

for (int i = 0; i < n; i++) { ... }

while (cond) { ... }
do { ... } while (cond);

switch (x) {
    case 1: ...; break;     // ⚠️ C 的 switch 不加 break 会"贯穿"到下一个 case
    default: ...; break;
}
```

> ⚠️ `switch` 的 **case 必须显式 `break`**，否则会继续执行下一个 case（C# 里不允许贯穿，C 里却允许，是常见 bug）。

---

## 7. 循环与表达式陷阱

### 7.1 `do-while` 至少执行一次

```c
int i = 6;
do { printf("%d", i--); } while (0);   // 输出 6
```
判断在**最后**，所以条件一开始就是假，循环体也已经跑了一遍。

### 7.2 `continue` 可能造成死循环

```c
int i = 0;
while (i < 10) {
    if (i < 1) continue;   // i==0 时一直 continue，i 永远是 0
    if (i == 5) break;
    i++;                   // ← 永远执行不到
}
```
`continue` 在 `while` 里**只跳回条件判断**，会跳过 `i++`。把 `i++` 写进 `while(...)` 或用 `for` 才安全。

### 7.3 循环结束后循环变量是「越界」的那个值

```c
int i, j;
for (i = 0; i < 10; i++) ;      // i = 10（不是 9）
for (i = 0; i < 2; i++)
    for (j = 0; j < 3; j++) ;   // j = 3（不是 2）
```
只有 `for (int i = ...)`（在括号里声明）时，循环结束 `i` 才**不存在**了。

```c
int k = 10;
while (k--);          // 条件为假时 k 已经减过了 → k = -1
```

### 7.4 负数取模：符号跟着被除数

```c
 7 % 4   //  3
-7 % 4   // -3    ← 不是 3
-1 % 4   // -1
```
所以若 `i` 可为负数，`i %= 4` 有 **7 种**可能值：`-3 -2 -1 0 1 2 3`。

### 7.5 复合赋值是右结合

```c
int a = 10;
a += a *= a;        // 先 a *= a → 100，再 a += 100 → 200
```
> 严格说这是**未定义行为**（同一表达式里多次改同一变量），gcc 会警告，但考试给固定答案。

### 7.6 短路会跳过副作用

```c
int x = 5, y = 7, z = 8;
z += x++ || y++ || ++z;    // x++ 为真 → 后面全不执行
// x=6, y=7, z=9
```
> `&&` / `||` 的结果只有 **0 / 1**，所以 `x && 1` ≡ `x != 0`（不是 `x == 1`）。

### 7.7 悬空 else（看花括号，不看缩进）

```c
if (a < b)
    if (b < 0) c = 0;
    else c++;          // ← 这个 else 配【内层】if
```
> 外层为假时整个 if 语句被跳过（c 不变），别以为会走 else。

### 7.8 `if(cond);` 的分号是空语句

```c
if (x > 0);        // if 体 = 空语句
    y = 1;         // 这行【总是】执行

if (x > 0)
    y = 1;;        // 多写分号 → else 找不到配对 → 编译错误
else
    y = 2;
```

---

## 8. 函数

```c
// 定义：返回类型 函数名(参数)
int add(int a, int b) {
    return a + b;
}

// 声明（原型）：只写签名，分号结尾。用于"定义在后面"时提前告诉编译器
int add(int a, int b);

void print_hello(void) {       // void = 无返回值 / 无参数
    printf("hi\n");
}
```

### 传值 vs 传地址（核心）

**C 的参数一律"传值"（复制一份）**，函数里改的是副本：

```c
void square_wrong(int n) { n = n * n; }   // 改的是副本
int a = 6;
square_wrong(a);        // a 还是 6！
```

想改调用者的变量，**必须传指针**（C 没有 `ref`）：

```c
void square(int *n) { *n = (*n) * (*n); }
square(&a);             // a 变成 36
```

三种"把结果送出函数"的方式：
| 方式 | 写法 | 场景 |
|------|------|------|
| 返回值 | `a = f(a);` | 只输出一个结果，最清晰 |
| 指针参数 | `f(&a);` | 要改调用者变量 / 输出多个结果 |
| 指针参数（数组） | `f(arr, n);` | 传数组、避免复制 |

---

# 第 2 部分 · 指针与数据组织

## 9. 指针（核心）

### 直觉

每个变量都住在内存某个位置，有**地址**。
- `&变量`：取地址
- 指针：**存地址的变量**
- `*指针`：解引用，顺着地址找到那个变量

### 声明与使用

```c
int a = 42;
int *p = &a;        // 声明"指向 int 的指针"，指向 a

printf("%d\n", *p); // 解引用 → 42
*p = 100;           // 改 p 指向的内存 → a 也变 100
```

⚠️ **`*` 有两个身份**：
- 类型后面跟名字 = **声明指针**：`int *p;`
- 单独用在变量前 = **解引用**：`*p = 100;`

### 两种语义（极其重要）

```c
int *p = &x;   // 别名：p 指向 x，改一个另一个跟着变
int b = a;     // 复制：b 是 a 的副本，各改各的互不影响
```
> C 里 `=` 默认是**复制值**，想要"引用同一份"就得用指针。

### 指针占多大
`sizeof(int*)` = 8 字节（64 位系统），和它指向什么类型无关。

---

## 10. 数组

| | C# | C |
|---|---|---|
| 声明 | `int[] a = new int[5];` | `int a[5];` |
| 取长度 | `a.Length` | ❌ 没有 |
| 越界 | 抛异常 | ❌ 不检查，未定义行为 |

```c
int a[5];                      // 5 个 int，未初始化（垃圾值）
int b[5] = {10,20,30,40,50};  // 全部初始化
int c[]  = {1,2,3};           // 自动大小 = 3
int d[5] = {1,2};             // 前两个 1,2，其余补 0

a[0] = 100;                    // 下标从 0 开始
```

### 核心：数组名 = 首元素地址

```c
int arr[5] = {10,20,30,40,50};
arr        // 就是 &arr[0]，一个地址
arr[i]     // 等价于 *(arr + i) 等价于 *(p + i)
```

### 指针运算

**指针 +1 移动的是"一个元素的大小"**：

| 类型 | `p+1` 实际移动 |
|------|---------------|
| `int*` | +4 字节 |
| `char*` | +1 字节 |
| `double*` | +8 字节 |

### 数组传参

```c
void print_arr(int *arr, int n) {   // 等价写法：int arr[]
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
}
int a[] = {1,2,3};
print_arr(a, 3);                    // 传数组名（已是地址，不用 &）
```

⚠️ **必须额外传长度 `n`**：数组传进函数后**退化成指针**，`sizeof(arr)` 得到的是指针大小（8），不是数组大小。
> 求长度套路：`sizeof(a)/sizeof(a[0])`（只能在定义数组的作用域里用）

> `arr` vs `&arr`：地址值相同，但类型不同。`arr` 是 `int*`（+1 移动 4 字节），`&arr` 是 `int(*)[5]`（+1 移动整个数组）。传参用 `arr`。

---

## 11. 字符串

### 本质：`char` 数组 + 结尾的 `\0`

```c
char s[] = "hello";     // 实际占 6 字节：h e l l o \0
sizeof(s)               // 6
strlen(s)               // 5（不含 \0）
```

- `'\0'`（NUL，ASCII 0）是**结束标记**
- `printf("%s")` 从头打印，遇到 `\0` 停
- 别混淆：`'\0'` = ASCII 0；`'0'` = ASCII 48

### 三种声明

```c
char s1[] = "hello";      // ① 数组，可改，大小自动 6
char s2[20] = "hello";    // ② 数组，预留 20 字节（安全）
char *s3 = "hello";       // ③ 指针 → 指向只读字面量【不能改！】
// s3[0] = 'H';  ❌ 崩溃
```

### 关键陷阱：不能用 `=` 和 `==`

```c
char a[] = "hi", b[10];
b = a;                    // ❌ 编译错误（数组不能整体赋值）
if (a == b) { }           // ❌ 合法但错！比较的是地址，不是内容

strcpy(b, a);             // ✅ 复制内容
if (strcmp(a, b) == 0)    // ✅ 比较内容（==0 表示相等）
```

### 读取字符串

```c
char name[20];
scanf("%s", name);        // 注意：不加 &（name 是数组=地址）
// ⚠️ 遇空格停、不检查长度（会溢出）

fgets(name, sizeof(name), stdin);   // 更安全：读整行且限长
```

### ⚠️ 缓冲区溢出
`strcpy` 等函数**不检查目标大小**，写爆就是经典安全漏洞。

---

## 12. 指针进阶

### 12.1 二级指针（指向指针的指针）

```c
int a = 42;
int *p = &a;        // 一级指针：p 存 a 的地址
int **pp = &p;      // 二级指针：pp 存 p 的地址

*pp;                // == p      （顺着 pp 找到 p）
**pp;               // == 42     （再解一层 = a）
```

| 表达式 | 类型 | 值 |
|--------|------|-----|
| `a` | `int` | 42 |
| `p` | `int *` | &a |
| `pp` | `int **` | &p |
| `*pp` | `int *` | &a（等于 p）|
| `**pp` | `int` | 42（等于 a）|

**为什么需要二级指针？** 因为函数要改**调用者的指针本身**（和 `swap` 要改外部变量同理，只是升了一级）：

```c
// 在函数里给调用者的指针分配内存
void fill(int **pp, int n, int val) {
    *pp = malloc(n * sizeof(int));   // ⚠️ 是 *pp = malloc，不是 pp = malloc
    if (*pp == NULL) return;
    for (int i = 0; i < n; i++) (*pp)[i] = val;
}

int *arr = NULL;
fill(&arr, 5, 7);        // 传二级指针：&arr
free(arr);
```

⚠️ 常见错误：
```c
void fill(int **pp, int n) {
    int *tmp = malloc(n * sizeof(int));   // ❌ 只改了局部变量 tmp
    int *pp2 = malloc(n * sizeof(int));   // ❌ 参数重名/改形参，都传不出去
}
```
一定要写 `*pp = malloc(...)`。

> 对应 C#：`Node **head` ≈ **`ref Node head`**（改引用本身）；`Node *head` ≈ 传引用类型的副本（只能改对象内部字段）。

### 12.2 指针数组 vs 数组指针（最容易混的一对）

```c
int *arr[5];        // 指针数组：数组里装 5 个 int*   → sizeof(arr) = 40（5 × 8）
int (*p)[5];        // 数组指针：一个指针，指向 int[5]  → sizeof(p) = 8
```

| | `int *a[5]`（指针数组）| `int (*p)[5]`（数组指针）|
|---|---|---|
| 本质 | 5 个元素的数组，元素是 `int*` | 1 个指针，指向「5 个 int 的数组」|
| `sizeof` | 40（64 位）| 8 |
| `+1` 移动 | 一个指针（8 字节）| 一整行（20 字节）|
| 典型用途 | 字符串数组、`argv` | 二维数组传参、行操作 |

**看括号**：`[]` 比 `*` 优先级高，所以 `int *a[5]` 就是 `int *(a[5])`（数组）；加括号强制先看 `*`，`int (*p)[5]` 才是指针。

```c
// 二维数组传参：必须用「数组指针」，不能写成 int **
void print_matrix(int (*m)[3], int rows) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < 3; j++)
            printf("%d", m[i][j]);
}

int mat[2][3] = {{1,2,3},{4,5,6}};
print_matrix(mat, 2);
```

### 12.3 函数指针

```c
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

int (*fp)(int, int) = add;    // 声明：fp 是「指向函数的指针」
fp(3, 5);                     // 8    （两种调用都行）
(*fp)(3, 5);                  // 8

fp = sub;                     // 换一个函数
```

**函数指针数组（做菜单分发）**：
```c
int (*ops[4])(int, int) = {add, sub, mul, divide};

int choice;
scanf("%d", &choice);
if (choice < 1 || choice > 4) { printf("无效\n"); return 1; }   // ⚠️ 一定要查范围
if (choice == 4 && y == 0)   { printf("除数不能为 0\n"); return 1; }
printf("%d", ops[choice - 1](x, y));
```

**回调函数（qsort）**：
```c
int cmp_asc(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;   // 升序；b-a 就是降序
}

int a[] = {3, 1, 2};
qsort(a, 3, sizeof(int), cmp_asc);   // <stdlib.h>
```
> 比较函数**必须**是 `int cmp(const void*, const void*)` 这个签名，先强转再取值。

**用 typedef 给函数指针起名（可读性大提升）**：
```c
typedef int (*BinOp)(int, int);
BinOp fp = add;
BinOp ops[4] = {add, sub, mul, divide};
```

---

## 13. 结构体 struct

把一组相关数据打包成**一个自定义类型**（相当于 C# 的 class 去掉方法）。

### 定义与使用

```c
struct Student {          // 定义类型
    char   name[20];
    int    age;
    double score;
};

int main(void) {
    struct Student s = {"张三", 18, 95.5};   // 声明并初始化
    s.age = 20;                              // 用 . 访问成员
    strcpy(s.name, "李四");                  // 字符串用 strcpy
    printf("%s %d %.1f\n", s.name, s.age, s.score);
}
```

### typedef：省掉 `struct` 前缀（推荐）

```c
typedef struct {
    char name[20];
    int  age;
} Student;

Student s = {"张三", 18};    // 不用再写 struct
```

### 结构体指针与 `->`

```c
Student s = {"张三", 18};
Student *p = &s;

(*p).age     // 先解引用再访问，写法繁琐
p->age       // 等价，箭头运算符（专门用于结构体指针）
// p->age == (*p).age == p[0].age
```

### 值语义（和 C# class 不同）

```c
Student a = s;      // 复制一整份，改 a 不影响 s
```

### 作为函数参数

```c
// 推荐：传指针（只传地址，省内存；能用 -> 修改）
void print(const Student *s) {          // const = 不修改它
    printf("%s %d\n", s->name, s->age);
}
// 传值：会复制整个结构体，浪费；传指针更好
```

### 结构体数组

```c
Student cls[3] = {
    {"张三", 18, 95.5},
    {"李四", 20, 88.0},
};
for (int i = 0; i < 3; i++)
    printf("%s %d\n", cls[i].name, cls[i].age);
```

---

## 14. 动态内存 malloc / free

### 为什么要它
`int arr[5];` 大小**编译期写死**。若想"用户输入几个就开几个"，必须运行时分配 —— 用**堆内存**。

```c
int n;
scanf("%d", &n);
int *arr = malloc(n * sizeof(int));   // 在堆上分配 n 个 int
```

### 三步曲

```c
#include <stdlib.h>       // malloc / free 在这里

int *arr = malloc(n * sizeof(int));   // 1) 申请
if (arr == NULL) { ... }              // 2) 检查是否成功
arr[i] = ...;                         //    使用（和数组一样）
free(arr);                            // 3) 释放
```

| 函数 | 作用 |
|------|------|
| `malloc(size)` | 分配 size 字节，返回首地址（失败返回 NULL）|
| `calloc(n, size)` | 分配 n×size 字节，**并清零** |
| `realloc(p, size)` | 调整已分配块的大小 |
| `free(p)` | 释放 |

### 常见错误（都会崩溃 / 泄漏）

- 忘记 `free` → 内存泄漏
- `free` 之后继续用 → use-after-free
- 同一块 `free` 两次 → double free
- 越界写堆内存 → 破坏其他数据 / 崩溃
- 不检查 `NULL` → 段错误

> 动态数组的大小**不能靠 `sizeof`**（那是指针大小 8），要另外记长度。

---

## 15. 链表

### 15.1 为什么需要链表

| | 数组 `int a[5]` | 链表 |
|---|---|---|
| 内存 | 一块**连续**内存 | 每个节点单独 `malloc`，**散落**在堆上 |
| 访问第 n 个 | `a[n]` 一步 O(1) | 从头 `next` 走 n 步 O(n) |
| 中间插入/删除 | 后面全部搬家 O(n) | 改两个指针 O(1) |
| 容量 | 固定（或 `realloc`）| 想加就加 |

### 15.2 `head` 是什么？为什么是 `Node **`

#### `head` 只是一个普通局部变量

```c
Node *head = NULL;      // 空链表 = 一个 NULL 指针
```

它住在 `main` 的栈帧里，类型 `Node*`，值是「第一个节点的地址」。**没有任何魔法**：

```
main 的栈帧
┌──────────┬─────────────────┐
│ 变量      │ 值               │
├──────────┼─────────────────┤
│ head     │ 0x…c66020       │
└──────────┴─────────────────┘
              │
              ▼  堆上（每个节点单独 malloc，不连续）
     ┌────────────────────┐      ┌────────────────────┐
     │ data = 2           │      │ data = 1           │
     │ next = 0x…c66040 ──┼─────▶│ next = NULL        │
     └────────────────────┘      └────────────────────┘
```

三个要点：

1. **`head` 不是节点**，它只是一张写着地址的「纸条」。纸条丢了整条链就找不回来（内存还在堆上，但没人指向它 → 泄漏）。
2. **链表能连起来靠的是节点里的 `next`**，不是 `head`。`head` 只是入口。
3. 从 `NULL` 到有链表，只发生在一行：`*head = p;`。第一次 `push_front` 时写进 `head` 的那个地址，就是整条链的诞生瞬间。

#### 参数永远是「复制」的：想改谁，就传谁的地址

| 你想改的东西 | 传什么 | 参数写成 |
|---|---|---|
| 节点里的 `data` / `next` | 节点的地址 | `Node *` |
| **`main` 里那个 `head` 变量本身** | `head` 的地址 = `&head` | `Node **` |

`push_front` / `push_back` / `free_list` / `reverse_list` 都要让 `main` 的 `head` 指向别处（新节点 / `NULL` / 新的头），所以必须传 `&head`。

**实测对比**（同一调用，两个版本）：

```c
void push_front_WRONG(Node *head, int value) {   // 错误版：一级指针
    Node *p = create_node(value);
    p->next = head;
    head = p;        // 只改了形参这份副本
}

void push_front_OK(Node **head, int value) {     // 正确版
    Node *p = create_node(value);
    p->next = *head;
    *head = p;       // 顺着地址改到 main 里那个 head
}
```

```
main 里 head 变量本身住在 0x7ffd161d78e0（这是 &head，类型 Node**）

=== 错误版 ===
调用前：main 的 head = (nil)
   [函数内] 收到 head = (nil)，&head（形参自己的地址）= 0x7ffd161d78b8
   [函数内] 改完之后 head = 0x57e9cdc66020   ← 内部看起来"成功了"
调用后：main 的 head = (nil)  ← 没变！
结果: (空)

=== 正确版 ===
调用前：main 的 head = (nil)
   [函数内] 收到 head = (nil)，&head（形参自己的地址）= 0x7ffd161d78e0
调用后：main 的 head = 0x57e9cdc66040  ← 变了！
结果: 1 -> NULL
```

看两个地址就懂了：

- 错误版里形参自己住在 `…78b8`，而 `main` 的 `head` 住在 `…78e0` —— **这是两个不同的变量**。新节点 malloc 出来了，地址却写进形参的副本里，函数一返回就丢 → `main` 的 `head` 还是 `NULL`，**内存泄漏**。
- 正确版里形参 `head` 的**值**就是 `0x7ffd161d78e0`（= `main` 的 `&head`）→ `*head = p;` 顺着一层地址，直接写进 `main` 的 `head`。

**C# 对照**：

```csharp
void PushFront(ref Node head)   // ← C 里就是 void push_front(Node **head)
void PushFront(Node head)       // ← C 里就是 void push_front(Node *head)
```

`Node **` ≈ **`ref Node`**（改引用本身）；`Node *` ≈ 传引用类型的副本（能改 `head.data`、`head.next`，但 `head = 别的节点` 传不出去）。

#### 为什么 `print_list` / `list_len` 用 `Node *` 就够了

```c
void print_list(Node *head)      // 复制一份 head，够用了
int  list_len(Node *head)        // 同理
```

它们**只读** `head` 的值（顺着它往右走），从不写 `head = …`。复制一份完全没问题。

> **口诀：函数里有 `head = ...` 或 `*head = ...` 吗？有 → `Node **`；只是顺着走 → `Node *`。**

### 15.3 结构体自引用

```c
typedef struct Node {          // ⚠️ 这个 Node 标签【不能删】
    int data;
    struct Node *next;         // 这里必须写 struct Node*
} Node;
```

**两个必须理解的点**：
1. 大括号里写 `struct Node *next` ：此刻 `Node` 这个 typedef 名字**还没生效**，只能用 `struct Node`
2. **`Node` 标签不能删！** 写成 `typedef struct { ... } Node;`（匿名结构体）时，里面的 `struct Node*` 指一个**从未定义的另一个类型** → 报错 `assignment to 'Node *' from incompatible pointer type 'struct Node *'`

### 15.4 四个基本操作

```c
Node *create_node(int value) {
    Node *p = malloc(sizeof(Node));
    if (p == NULL) { printf("分配失败\n"); exit(1); }
    p->data = value;
    p->next = NULL;
    return p;
}

// 头插 O(1)：要改外面的 head 指针本身 → Node**
void push_front(Node **head, int value) {
    Node *p = create_node(value);
    p->next = *head;
    *head = p;
}

// 尾插 O(n)：注意要【停在最后一个节点】，不是走到 NULL
void push_back(Node **head, int value) {
    Node *p = create_node(value);
    if (*head == NULL) { *head = p; return; }   // 空链表特判
    Node *cur = *head;
    while (cur->next != NULL) cur = cur->next;  // ⚠️ 是 cur->next != NULL
    cur->next = p;
}

// 遍历
void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL\n");
}

int list_len(Node *head) {                      // 只读，传 Node* 就够
    int n = 0;
    for (Node *p = head; p != NULL; p = p->next) n++;
    return n;
}

// 释放：必须先存 next 再 free
void free_list(Node **head) {
    Node *p = *head;
    while (p != NULL) {
        Node *next = p->next;    // ⚠️ free 之后就再也读不到 p->next 了
        free(p);
        p = next;
    }
    *head = NULL;
}
```

### 15.5 五个必挂钩子

**① `Node*` 还是 `Node**`？**（原理见 15.2）

| 操作 | 参数 | 原因 |
|------|------|------|
| 遍历/求长度（只读）| `Node *head` | 不改 head 本身 |
| 头插/尾插/删除/反转 | `Node **head` | 要改 head 指向谁 |

**② 尾插的循环条件**：`while (cur->next != NULL)`。写成 `while (cur != NULL)` 会让 cur 变成 NULL，再 `cur->next = p` → 访问地址 `0x8` → **段错误**。

**③ 空链表要特判**：`*head == NULL` 时 `cur->next` 直接崩。

**④ `free` 前先存 `next`**：`free` 之后那块内存不归你了，再读 `p->next` 是 use-after-free（ASan 会报）。

**⑤ 临时变量不是总需要**：纯粹遍历时 `p = p->next` 就行；只有要 `free` 时才需要先存 next。判断标准：**这一步之后 p 指向的内存还有效吗？**

### 15.6 反转链表（三指针）

**为什么要 `Node **`**：反转后头会变（`2 -> 1 -> 3` 变成 `3 -> 1 -> 2`），`main` 的 `head` 必须从「2 的地址」改成「3 的地址」。改 `head` → `Node **`。

**不要想「整条链怎么反过来」，只想「每轮处理一个节点」**。两个变量的含义就是解题全部秘密：

| 变量 | 含义 |
|---|---|
| `prev` | **已经反转好**的那段链表的头 |
| `cur` | **还没处理**的那段链表的头 |

一开始什么都没反转：`prev = NULL`，`cur = *head`（原头）。每轮只做一件事：**把 `cur` 这个节点摘下来，挂到 `prev` 前面**。

```c
void reverse_list(Node **head) {
    Node *prev = NULL, *cur = *head;
    while (cur != NULL) {
        Node *next = cur->next;   // ① 先记住下一个，否则②之后就找不到了
        cur->next = prev;         // ② 掉头：挂到已反转段的头部
        prev = cur;               // ③ prev 前进一格
        cur = next;               // ④ cur 前进一格
    }
    *head = prev;                 // 新头是原来的尾巴
}
```

⚠️ **② 会覆盖掉 `cur->next`，所以 ① 必须先执行**——四步顺序不能乱。

**手动跑一遍 `2 -> 1 -> 3 -> NULL`**（拿纸抄一遍，比看十遍代码管用）：

| 轮次 | 开始时 `prev` | 开始时 `cur` | ① `next` | ② `cur->next` | ③ `prev` | ④ `cur` | 链表现状 |
|---|---|---|---|---|---|---|---|
| 初始 | NULL | 2 | — | — | — | — | 2→1→3→NULL |
| 1 | NULL | 2 | 1 | NULL | 2 | 1 | 2→NULL，1→3→NULL |
| 2 | 2 | 1 | 3 | 2 | 1 | 3 | 1→2→NULL，3→NULL |
| 3 | 1 | 3 | NULL | 1 | 3 | NULL | 3→1→2→NULL |
| 结束 | 3 | NULL | — | — | — | — | `*head = prev;` → **3→1→2→NULL** |

```
初始：NULL  [2] -> [1] -> [3] -> NULL
      prev  cur
结束：NULL <- [2] <- [1] <- [3]   prev=3
                          ▲
                     *head = prev
```

### 15.7 按值删除（要处理删头）

```c
int delete_value(Node **head, int value) {
    int deleted = 0;

    // ① 头部可能连续多个都要删 → while，不是 if
    while (*head != NULL && (*head)->data == value) {
        Node *t = *head;
        *head = t->next;
        free(t);
        deleted++;
    }

    // ② 中间/尾部：需要 prev
    Node *cur = *head;
    while (cur != NULL && cur->next != NULL) {
        if (cur->next->data == value) {
            Node *t = cur->next;
            cur->next = t->next;
            free(t);
            deleted++;
        } else {
            cur = cur->next;   // ⚠️ 删了就不动 cur，否则会跳过节点
        }
    }
    return deleted;
}
```

### 15.8 快慢指针

```c
Node *find_middle(Node *head) {
    Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;          // 每次 1 步
        fast = fast->next->next;    // 每次 2 步
    }
    return slow;
}
```
> 同一个套路还能做：判断有无环（快慢相遇即有环）、找倒数第 k 个、判回文。

---

# 第 3 部分 · 工程、库与调试

## 16. 多文件编译与头文件

### 约定：`.h` 放声明，`.c` 放实现

**`math_utils.h`**
```c
#ifndef MATH_UTILS_H      // 头文件保护：防止被重复 include
#define MATH_UTILS_H

int add(int a, int b);    // 只写声明
int mul(int a, int b);

#endif
```

**`math_utils.c`**
```c
#include "math_utils.h"   // 包含自己的头文件，保证声明/实现一致

int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }
```

**`main.c`**
```c
#include <stdio.h>
#include "math_utils.h"

int main(void) {
    printf("%d\n", add(3, 5));
    return 0;
}
```

**编译**：`gcc main.c math_utils.c -o app`

### 编译 vs 链接（重要区别）

| 问题 | 阶段 | 报错 |
|------|------|------|
| 漏了 `.h` | **编译**期 | `fatal error: xxx.h: No such file or directory` |
| 漏了 `.c` | **链接**期 | `undefined reference to 'add'`（找不到函数**实现**）|

> `#include` 让编译器**认识**函数（有声明即可编译过）；链接器负责把**实现**接起来。两者是不同阶段。

### 头文件保护
```c
#ifndef XXX_H      // 如果没定义过
#define XXX_H      // 就定义它
// ... 内容 ...
#endif
```
或用 `#pragma once`（更简单，广泛支持）。

---

## 17. 文件读写

### 打开与关闭

```c
#include <stdio.h>

FILE *f = fopen("data.txt", "w");     // 打开
if (f == NULL) {                       // ⚠️ 必须检查！
    printf("打开失败\n");
    return 1;
}
// ... 读写 ...
fclose(f);                             // ⚠️ 必须关闭
```

**铁律：每次 `fopen` 必须配一次 `fclose`**（不关会泄漏，数据可能没落盘）。可以**复用同一个 `FILE*` 变量**，但每次打开都要单独关闭。

### 打开模式

| 模式 | 含义 |
|------|------|
| `"r"` | 只读（文件必须存在）|
| `"w"` | 只写（**清空**原内容，不存在则创建）|
| `"a"` | 追加（在末尾接着写）|
| `"r+"` | 读写 |
| `"rb"` / `"wb"` | 二进制模式 |

### 读写函数（"f" 前缀 = 带文件参数）

```c
fprintf(f, "%s %d\n", name, age);      // 写：和 printf 一样，多一个文件参数
fscanf(f, "%19s %d", name, &age);      // 读：和 scanf 一样，多一个文件参数
fgets(line, sizeof(line), f);          // 安全读一行
fputs("...", f);                       // 写字符串
```

- `fscanf` 返回成功读到的个数（`== 2` 表示成功读了两个）
- `fgets` 读到文件末尾或出错返回 `NULL`（`while (fgets(...) != NULL)`）

### 路径是相对"当前目录"
`fopen("data.txt", ...)` 找的是**运行程序时所在目录**下的文件，不是源文件所在目录。

---

## 18. 常用库函数速查

### `<stdio.h>`
| 函数 | 作用 |
|------|------|
| `printf(fmt, ...)` | 格式化输出 |
| `scanf(fmt, ...)` | 格式化输入 |
| `fgets(buf, n, stdin)` | 安全读一行 |
| `fopen` / `fclose` | 打开/关闭文件（第 9 课）|
| `fprintf` / `fscanf` | 文件读写（第 9 课）|

### `<string.h>`
| 函数 | 作用 | C# 对应 |
|------|------|---------|
| `strlen(s)` | 长度（不含 `\0`）| `s.Length` |
| `strcpy(dst, src)` | 复制 | `b = a` |
| `strcmp(a, b)` | 比较，相等返回 0 | `a.CompareTo(b)` |
| `strcat(dst, src)` | 拼接 | `a + b` |
| `strchr(s, c)` | 找字符 | `IndexOf` |

### `<stdlib.h>`
| 函数 | 作用 |
|------|------|
| `malloc` / `free` | 动态内存（第 8 课）|
| `atoi` / `atof` | 字符串转数字 |
| `abs` | 绝对值 |
| `rand` / `srand` | 随机数（下面单独一节）|

### 随机数：`rand` / `srand`（考试必考）

```c
#include <stdlib.h>   // rand, srand, RAND_MAX
#include <time.h>     // time
```

三句话记住机制：

1. `rand()` 返回 `[0, RAND_MAX]` 的**伪**随机整数
2. 不调 `srand` → 种子固定为 **1** → 每次运行输出的序列**一模一样**（调试方便，做游戏就是 bug）
3. `srand(seed)` 设种子，**整个程序只调一次**，惯例写 `srand((unsigned)time(NULL));`

| 想要的范围 | 写法 |
|---|---|
| `[0, n-1]` | `rand() % n` |
| `[1, n]` | `rand() % n + 1` |
| `[a, b]` | **`a + rand() % (b - a + 1)`** ← 最常考 |
| `[0, 1)` 的浮点 | `rand() / (double)RAND_MAX` |

闭区间公式推导：`b - a + 1` 是元素个数，`%` 得到 `[0, b-a]`，加上 `a` 才是 `[a, b]`。

实测：骰子 6000 次，六面各约 1000 次

```
面1: 962  面2: 1010  面3: 1060  面4: 974  面5: 1004  面6: 990
```

完整例子：

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned)time(NULL));        // 只调一次！

    int cnt[7] = {0};                   // 只用 1..6，0 不用
    for (int i = 0; i < 6000; i++)
        cnt[rand() % 6 + 1]++;

    for (int f = 1; f <= 6; f++)
        printf("面%d: %d\n", f, cnt[f]);
    return 0;
}
```

**四个常见错**

| 错法 | 后果 |
|---|---|
| `srand` 写在循环里 | 同一秒内种子相同，每次都重置 → 实测输出 `1 1 1 1 1` |
| `rand() % (b - a) + a` | 差一，**取不到 b** |
| 忘了 `#include <time.h>` | `time` 隐式声明，C23 直接报错 |
| 以为 `RAND_MAX` = 32767 | glibc 是 **2147483647**，VC/Turbo C 才是 32767；题目给了就按题目算 |

[易错] `rand() % n` 有轻微**取模偏差**（`RAND_MAX + 1` 除不尽 `n`），考试不考，但要知道它不是均匀分布。`srand(1)` 与不调 `srand` 完全等价。

> **C# 对照**：`new Random()` 自动播种；`r.Next(a, b)` 是**左闭右开**——`r.Next(1, 7)` 才是 1~6，而 C 里要写 `rand() % 6 + 1`。两种语言都没差一，差一位。

> **考试题两种**：① 问「怎样产生 `[a,b]` 的随机整数」→ 背公式；② 给固定种子的代码问输出 → **依赖实现**（glibc 与 VC 的序列不同），这类题一定配一张 rand 序列表，照表数即可。

### `<math.h>`

| 函数 | 作用 | 例子 |
|------|------|------|
| `sqrt(x)` | 平方根 | `sqrt(16)` = 4.0 |
| `pow(x,y)` | x 的 y 次方 | `pow(2,10)` = 1024 |
| `fabs(x)` | 浮点绝对值 | `fabs(-3.5)` = 3.5 |
| `ceil(x)` | 向上取整 | `ceil(3.2)` = 4 |
| `floor(x)` | 向下取整 | `floor(3.8)` = 3 |
| `round(x)` | 四舍五入 | `round(3.5)` = 4 |
| `fmod(x,y)` | 浮点取余 | `fmod(7.5,2)` = 1.5 |
| `log(x)` / `log10(x)` | 自然对数 / 以10为底 | `log10(1000)` = 3 |
| `exp(x)` | e 的 x 次方 | `exp(1)` = 2.718 |
| `sin/cos/tan(x)` | 三角函数（弧度）| |

⚠️ `abs` 是 `<stdlib.h>` 的**整数**绝对值，`fabs` 才是 `<math.h>` 的**浮点**绝对值。
> Linux 下编译需加 `-lm`：`gcc a.c -o a -lm`。

---

## 19. 调试与常见崩溃

### Segmentation fault（段错误）

程序访问了"不该访问的内存"，被操作系统击毙。**没有异常、没有提示，直接死**。

| 原因 | 例子 |
|------|------|
| 解引用空指针 | `int *p = NULL; *p = 5;` |
| 野指针（未初始化）| `int *p; *p = 5;` |
| 数组越界 | `arr[100000] = 5;` |
| free 之后再用 | `free(p); *p = 5;` |
| 改只读字符串字面量 | `char *s = "hi"; s[0] = 'H';` |
| 无限递归（栈溢出）| 函数无限自调 |
| `fopen` 返回 NULL 未检查就 `fgets` | `fgets(..., NULL);` |

退出码 `139` = `128 + 11`（信号 `SIGSEGV`）。

### 用 AddressSanitizer 精确定位（强烈推荐）

```bash
gcc -g -fsanitize=address 文件.c -o 输出 -Wall -Wextra
./输出
```

它会打印**出错文件与行号**，还能抓内存泄漏、越界、use-after-free：

```
==ERROR: AddressSanitizer: SEGV on unknown address 0x000000000000
    #0 ... in main /tmp/s1.c:4      ← 就是这一行
```

---

# 第 4 部分 · 复习与速查

## 20. 常见坑总结

1. `printf` 第一个参数必须是格式串，不能直接传变量
2. `scanf` 格式串**不能写提示文字**；读普通变量**要加 `&`**
3. 漏 `&` → 程序崩溃/诡异行为，编译器不一定报错
4. 数组**越界不报错**（未定义行为）
5. 数组不能 `=` 赋值、不能用 `==` 比较（要用 `strcpy`/`strcmp`）
6. `sizeof` / `strlen` 返回 `size_t`，打印用 `%zu`
7. 局部变量**不初始化 = 垃圾值**
8. **整数溢出**不报错，会绕回
9. **除以零**直接崩溃（不是异常）
10. `switch` 不写 `break` 会"贯穿"
11. 整数除法会**截断**小数
12. 传数组给函数会**退化成指针**，`sizeof` 失真，必须另传长度
13. `char *s = "字面量"` 是**只读的**，不能改
14. `.gitignore` 不支持行尾注释；已跟踪文件要 `git rm --cached`
15. `fopen` 之后**必须检查 NULL**，否则 `fgets`/`fprintf` → 段错误
16. `scanf` 读普通变量/成员要 `&`；`printf` 要值不要 `&`（别搞反）
17. `malloc` 用完必须 `free`；越界写堆内存会破坏数据 / 崩溃
18. `%s` 读字符串不加宽度会溢出 → 用 `%19s`（数组容量 - 1）
19. 段错误没有提示 → 用 `gcc -g -fsanitize=address` 定位行号

---

## 21. C# → C 对照表

| C# | C |
|----|----|
| `using System;` | `#include <stdio.h>`（机制不同：粘贴）|
| `class` / 方法 | 只有函数（顶层）|
| `static void Main()` | `int main(void)` |
| `Console.WriteLine` | `printf(...\n)` |
| `Console.ReadLine` + `Parse` | `scanf` / `fgets` + `atoi` |
| `string`（不可变对象）| `char[]` + `\0`（可变）|
| `bool` | 用 `int`（0 假，非 0 真）|
| `int`（永远 4 字节）| `int`（大小不保证）|
| `List<int>` | `int*` + `malloc` + 手动记长度 |
| `ref` 参数 | 传指针 `&` / `*` |
| 委托 | 函数指针 |
| 泛型 | 无（`void*` / 宏）|
| 异常 | 返回错误码 / `errno` |
| GC 自动回收 | `malloc` / `free` 手动管理 |
| 数组带边界检查 | 无边界检查 |
| `class`（引用类型，有方法）| `struct`（值类型，只有数据；方法用函数实现）|
| `new Student()` | `Student s;`（栈）或 `malloc`（堆）|
| `File.ReadAllText` | `fopen` + `fgets` + `fclose` |

---

## 22. 考试题型与程序题模板

> 期中卷范围只到「控制流」（变量/类型、运算符、`scanf`/`printf`、`if`/`switch`），但坑密度极高

### 22.1 `scanf` 格式串里的字符分两类

| 格式串里写的 | 输入要求 |
|---|---|
| **空白字符**（空格、`\t`、`\n`）| 匹配输入中**任意数量**的空白（含 0 个）|
| **非空白字符**（`,` `-` `(` `)` `=` `:`）| 输入里必须**一个一个精确对上** |

```c
scanf("a=%d,b=%d,c=%d", &a, &b, &c);
// 必须输入： a=1,b=3,c=2
// a=1 b=3 c=2  ❌  逗号不能换成空格
// 1,3,2        ❌  少了 a= b= c=
```

### 22.2 输出格式速查

| 写法 | 效果 |
|------|------|
| `%.2f` | 保留 2 位小数（四舍五入）|
| `%03d` | 宽 3，**前面补 0**（`%3d` 是补空格）|
| `%04d` | 宽 4，补 0 |
| `%5.2f` | 宽 5，2 位小数 |
| `%.2lf` | `printf` 里与 `%.2f` 等价（`l` 可省）；但 `scanf` 读 `double` **必须** `%lf` |

### 22.3 四个高频程序题模板

**模板 1 · 公式类（华氏 → 摄氏）**
```c
double F, C;
scanf("%lf", &F);
C = 5.0 / 9 * (F - 32);     // ⚠️ 5.0/9，写 5/9 结果恒为 0
printf("摄氏温度为%.2f\n", C);
```

**模板 2 · 带固定字符的输入 + 补零输出（电话号码）**
```c
int a, b, c;
scanf("(%d)%d-%d", &a, &b, &c);      // 输入：(404)017-6900
printf("%03d.%03d.%04d\n", a, b, c); // 输出：404.017.6900
```

**模板 3 · 分段累进（算税）**
```c
double tax;
if (income <= 800)        tax = 0;
else if (income <= 1200)  tax = (income - 800) * 0.05;
else if (income <= 2000)  tax = (income - 1200) * 0.08 + 400 * 0.05;
else                      tax = (income - 2000) * 0.2 + 800 * 0.08 + 400 * 0.05;
printf("%.2f\n", tax);
```
> 分段**累进**：每一档只对超出部分计税，前面的档要加起来。收入 8345 → 1353.00

**模板 4 · 整除条件**
```c
if (n % 3 == 0 && n % 5 == 0 && n % 7 == 0) printf("YES\n");
else                                        printf("NO\n");
```
> 「同时」用 `&&`；负数、0 也能被整除（`0%3==0` 成立）

### 22.4 提交前自查清单

1. `scanf` 读 `double` 用 `%lf`，普通变量都带 `&`，读字符串/数组**不带** `&`
2. 输出小数位数对吗？`%.2f` 有没有漏
3. 题目要求的固定文字（`摄氏温度为`）有没有一字不差
4. 补零用 `%03d` 而不是 `%3d`
5. 整数除法是否写成了 `5/9`（要 `5.0/9`）
6. 多分支的边界（`<=` 还是 `<`）跟题目一致吗
7. `switch` 的每个 case 都有 `break` 吗（除非故意贯穿）
8. 除以零、数组越界、`malloc` 后判 `NULL` —— 上机时最容易在这崩
