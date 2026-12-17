#include <stdlib.h>
#include "student.h"

int main(void)
{
    Student buf[MAX];

    int n = load_students("scores.txt", buf, MAX);
    if (n < 0)
        return 1;
    printf("[读入] %d 个学生\n\n", n);

    calc_avg(buf, n);
    qsort(buf, n, sizeof buf[0], cmp_by_avg);
    print_all(buf, n);

    printf("\n[前三名] ");
    for (int i = 0; i < n && i < 3; i++)
        printf("%s ", buf[i].name);
    printf("\n");

    save_report("result.txt", buf, n);
    printf("[已写出] result.txt\n");
    return 0;
}