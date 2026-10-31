#include <stdio.h>
#include <stdlib.h>

char* load(char* pfile);

int main(){
char path[500];
printf("Please enter the path.\n");
scanf("%s",path);
char* File = load(path);
if(File == 0){
    printf("error.\n");
    return 1;
}
printf("%s",File);
free(File);
    return 0;
}


char* load(char* pfile){
    FILE* file = fopen(pfile,"r");
    if(file == 0){
        return 0;    
    }
    char* File = malloc(100000);
    if(File ==0){
        fclose(file);
        return 0;
    }
long Store = fread(File,1,100000,file);
 File[Store]=0;

 fclose(file);
 return File;
}
