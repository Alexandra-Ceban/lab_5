#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "header.h"
Type choose_() {
    int choice;
    do {
        printf("Enter account type 0-deposit, 1-salary, 2-bonus: ");
        scanf("%d", &choice);
        if(choice < 0 || choice > 2) printf("Invalid type. Try again.\n");
    } while(choice < 0 || choice > 2);
    return (Type)choice;
}
Duration durata(int d1, int m1, int y1, int d2, int m2, int y2) {
    Duration dur;
    if(d2 < d1) {
        m2--;    // borrow one month
        d2 += 30;    // add 30 days
    }
    dur.days = d2 - d1;

    // Borrow months if needed
    if(m2 < m1) {
        y2--;
        m2 += 12;
    }
    dur.months = m2 - m1;

    dur.years = y2 - y1;

    return dur;
}
void calculate(Bank *b, int n, FILE *o) {
    time_t t = time(NULL);
    struct tm *now = localtime(&t);

    int currentDay = now->tm_mday;
    int currentMonth = now->tm_mon + 1;
    int currentYear = now->tm_year + 1900;

    int total_days[n];

    // Compute approximate total days for sorting
    for(int i=0;i<n;i++){
        Duration dur = durata(b[i].opening.day, b[i].opening.month, b[i].opening.year,
                                      currentDay, currentMonth, currentYear);
        total_days[i] = dur.years*365 + dur.months*30 + dur.days;
    }

    // Bubble sort descending
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-1-i;j++){
            if(total_days[j] < total_days[j+1]){
                int tmp = total_days[j];
                total_days[j] = total_days[j+1];
                total_days[j+1] = tmp;

                Bank tmpb = b[j];
                b[j] = b[j+1];
                b[j+1] = tmpb;
            }
        }
    }

    // Print durations
    fprintf(o,"Descending sorting of duration time:\n");
    for(int i=0;i<n;i++){
        Duration dur = durata(b[i].opening.day, b[i].opening.month, b[i].opening.year,
                                      currentDay, currentMonth, currentYear);
        fprintf(o,"Client: %s %s | Duration: %d years, %d months, %d days\n",
                b[i].name, b[i].surname, dur.years, dur.months, dur.days);
    }
}
