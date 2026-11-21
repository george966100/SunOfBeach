#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void HANNAH(char c[]){
    int i = 0;
    while(c[i] != '\0'){
        c[i] = tolower((unsigned char)c[i]);
        i++;
    }
}

char** tokenize(char text[], int *out){
    *out = 0;
    char** words = malloc(sizeof(char*) * 50);
    if(words == NULL){
        return NULL;
    }

    int wordStart = -1;
    int wordCount = 0;

    for(int i=0; text[i]!='\0'; i++){
        if(isalpha(text[i])){
            if(wordStart == -1){
                wordStart = i;
            }
        }else{
            if(wordStart != -1){
                int len = i - wordStart;
                char* newWord = malloc(len + 1);
                for(int j=0; j<len; j++){
                    newWord[j] = text[wordStart + j];
                }
                newWord[len] = '\0';
                words[wordCount] = newWord;
                wordCount++;
                wordStart = -1;
            }
        }
    }
    if(wordStart != -1){
        int len = 0;
        while(text[wordStart + len] != '\0' && isalpha(text[wordStart + len])){
            len++;
        }
        char* newWord = malloc(len + 1);
        for(int j=0; j<len; j++){
            newWord[j] = text[wordStart + j];
        }
        newWord[len] = '\0';
        words[wordCount] = newWord;
        wordCount++;
    }

    *out = wordCount;
    return words;
}
