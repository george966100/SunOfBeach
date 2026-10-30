#include <stdio.h>
#include <stdlib.h>
void print(char* pfile);


int main(){
char path[500];
printf("Please enter the path.\n");
scanf("%s",path);
print(path);
    return 0;
}

   void print(char* pfile){
    char buffer[1024];
    FILE* file = fopen(pfile,"r");
if(file==0){
    printf("do not find the file.\n");
    return;
}
while(fgets(buffer,sizeof(buffer),file)!=0){
    printf("%s",buffer);
}
fclose(file);
}

