#include "student.h"

int load_students(const char *path, Student *buf, int max)
{
    FILE *fp = fopen(path, "r");
    if (fp == NULL)
    {
        perror(path);
        return -1;
    }
    int n = 0;
    while (n < max && fscanf(fp, "%d %31s %f %f %f", &buf[n].id, buf[n].name, &buf[n].score[0], &buf[n].score[1], &buf[n].score[2]) == 5)
    {
        n++;
    }
    fclose(fp);
    return n;
}

void calc_avg(Student *s, int n)
{
    for (int i = 0; i < n; ++i)
    {
        s[i].avg = (s[i].score[0] + s[i].score[1] + s[i].score[2]) / 3.0;
    }
}

int cmp_by_avg(const void *a, const void *b)
{
    const Student *x = a;
    const Student *y = b;
    if (x->avg > y->avg)
    {
        return -1;
    }
    if (x->avg < y->avg)
    {
        return 1;
    }
    return 0;
}

void print_all(const Student *s, int n)
{
    printf("%3s  %-8s %6s %6s %6s %8s\n", "id", "name", "s1", "s2", "s3", "avg");
    int i;
    for (i = 0; i < n; ++i)
    {
        printf("%3d  %-8s %6.1f %6.1f %6.1f %8.2f\n", s[i].id, s[i].name, s[i].score[0], s[i].score[1], s[i].score[2], s[i].avg);
    }
}

int save_report(const char *path, const Student *s, int n)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL)
    {
        perror(path);
        return -1;
    }
    fprintf(fp, "id,name,avg\n");
    int i;
    for (i = 0; i < n; ++i)
    {
        fprintf(fp, "%d,%s,%.2f\n", s[i].id, s[i].name, s[i].avg);
    }
    fclose(fp);
    return n;
}