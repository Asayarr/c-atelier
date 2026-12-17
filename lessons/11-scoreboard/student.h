#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#define MAX 100
typedef struct
{
    int id;
    char name[32];
    float score[3]; // 三门课
    float avg;
} Student;
int load_students(const char *path, Student *buf, int max);
void calc_avg(Student *s, int n);
int cmp_by_avg(const void *a, const void *b);
void print_all(const Student *s, int n);
int save_report(const char *path, const Student *s, int n);

#endif