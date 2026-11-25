#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void HANNAH(char c[]){
    int i = 0;
    while(c[i] != 0){
        c[i] = tolower((unsigned char)c[i]);
        i++;
    }
}

char* ZIHAN(char text[], int *out){
    int count = 0;
// count how many new words start after space
    for(int i=0; text[i]!=0; i++){
        if(text[i] == ' ' && text[i+1] != ' '){
            count++;
        }
    }
    *out = count +1;
// allocate memory for token pointers
    char** tokens = malloc(sizeof(char*) * (*out));
    tokens[0] = text;
    int idx = 1;
    for(int i=0; text[i]!=0; i++){
        if(text[i] == ' '){
            text[i] = '\0';
            tokens[idx] = &text[i+1];
            idx++;
        }
    }
    return (char*)tokens;
}

void WANG(char *tokens, int count){
}

// load: read content from text file into allocated memory
char* load(char* pfile);

int main (){
    char path[500];
    printf("Please enter the path.\n");
    scanf("%s",path);
    char* File = load(path);
    if(File == 0){
        printf("error.\n");
        return 1;
    }
    HANNAH(File);
    int tokenNum;
    char* words = ZIHAN(File, &tokenNum);
    printf("word count: %d\n", tokenNum);
    free(File);
    free(words);
    return 0;
}

// load function implementation: open file and read text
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
