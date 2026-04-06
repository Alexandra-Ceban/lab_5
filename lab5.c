#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(){
 char sentence[1000];
printf("Enter your text: ");
fgets(sentence, sizeof(sentence), stdin);

FILE *f = fopen("input1.txt", "w");
    if (f != NULL) {
        fputs(sentence, f);
        fclose(f);
    }
    else {printf("No file with such actions"); return 1;}
f= fopen("input1.txt","r");
fgets(sentence, sizeof(sentence), f);
fclose(f);
int len= strlen(sentence);
int count=0;
int lungime_2=0;

for(int i=0;i<len;i++)
{ //calculating total sentences.
    if (sentence[i]=='.'){
        count++;
        if(count==1 ){
               int next= i+1;// go to next position
               while(next<len && sentence[next]!='.')
               {
                lungime_2++;
                next++;
               }
               }
        }
    }
  printf("Your text has %d sentences\n", count);
  if (count>=2){printf("The second sentence is %d characters long\n", lungime_2);}
   if(count<2) printf("There is no second sentence\n");

FILE *file= fopen("output.txt", "w");
if(file!=NULL){
    fprintf(file,"Your text is:%s ", sentence);
   fprintf(file,"\nYour text has %d sentences\n", count); //saving text to file
    fprintf(file,"The second sentence is %d characters long", lungime_2);
    fclose(file);
}
 else{ printf("No file with such actions"); return 1;}
    return 0;
}

