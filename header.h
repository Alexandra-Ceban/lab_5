
#ifndef HEADER_H
#define HEADER_H
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
typedef struct {
    int years;
    int months;
    int days;
} Duration;

typedef struct{
int day;
int month;
int year;
}Time;

typedef enum{
deposit,
 salary,
 bonus
}Type;

typedef struct{
int account;
char name[30];
char surname[30];
Type type;
long long money;
Time opening;
Time last;

} Bank;
Type choose_();
Duration durata(int d1, int m1, int y1, int d2, int m2, int y2);
void calculate(Bank *b, int n, FILE *o);

#endif
