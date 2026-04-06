#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "header.h"

int main(){

FILE *f= fopen("experiment.txt","w");
    if (f == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
//open and write the data in the file and then display
int n; //number of clients at Bank
    printf("Enter the number of clients:");
    scanf("%d",&n);
    Bank *b = malloc(n*sizeof(Bank));
    if(b == NULL){
    printf("Memory allocation failed\n");
    return 1;
}

    printf("Welcome to the virtual Bank, please enter following data:\n");
     char *typeNames[] = {"Deposit", "Salary", "Bonus"};
    for(int i=0;i<n;i++)
    {
     printf("Client %d:\n",i+1);
     printf("Enter account number:");
scanf("%d",&b[i].account);
printf("Enter name:");
scanf("%s",b[i].name); //arrays already behave like pointers
printf("Enter surname:");
scanf("%s",b[i].surname);

b[i].type=choose_();
printf("Enter money at open day: ");
scanf("%lld", &b[i].money);
printf("Enter account open day,month,year:");
scanf("%d %d %d",&b[i].opening.day,&b[i].opening.month,&b[i].opening.year);

printf("Enter last access day,month year: ");
scanf("%d %d %d",&b[i].last.day,&b[i].last.month,&b[i].last.year);

//saving info to our file
fprintf(f, "Account: %d | Name: %s %s | Type: %s | Money: $%lld\n", b[i].account, b[i].name, b[i].surname, typeNames[b[i].type],b[i].money);
fprintf(f," Opened: %d/%d/%d | Last day access:%d/%d/%d\n",b[i].opening.day, b[i].opening.month, b[i].opening.year, b[i].last.day, b[i].last.month, b[i].last.year);
}
fclose(f);
//display on the screen
printf("-----------------------------------------------------\n");
for(int i=0;i<n;i++)
{
  printf("account number:%d\n",b[i].account);
printf("name:%s\n",b[i].name);
printf("surname:%s\n",b[i].surname);
printf("Money at open day: %lld\n", b[i].money);
printf("Account open day,month,year:%d %d %d\n",b[i].opening.day,b[i].opening.month,b[i].opening.year);
printf("last access day,month year: %d %d %d\n",b[i].last.day,b[i].last.month,b[i].last.year);
}
//calculate duration from opening till todays time
FILE *o= fopen("outputt.txt","w");
if(o==NULL){
    printf("Error opening!");
    return 1;
}

calculate(b,n,o);
fclose(o);
//merge experiment and output files to result.txt
f=fopen("experiment.txt","r");
if(f==NULL){
    printf("Error opening!");
    return 1;
}
o=fopen("outputt.txt","r");
if(o==NULL){
    printf("Error opening!");
    return 1;
}
FILE *r=fopen("result.txt","w");
if(r==NULL){
    printf("Error opening!");
    return 1;
}
char temp[256];
while(fgets(temp,sizeof(temp),f)!=NULL)
{
    fputs(temp,r);
}

char temp1[256];
while(fgets(temp1,sizeof(temp1),o)!=NULL)
{
    fputs(temp1,r);
}
fclose(r);
fclose(o);
fclose(f);
free(b);
return 0;
}
