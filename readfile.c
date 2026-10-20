#include <stdio.h>

int main (){

char path[500];

printf("Please enter the path.\n");

scanf("%s",path);

FILE* file = fopen(path,"r");

char buffer[1000] ={0}; 

if (file == NULL){
    printf("error");
    return 1;
}

while(fgets(buffer,sizeof(buffer),file) !=NULL){
    printf("%s",buffer);

}
fclose(file);
    return 0;
}