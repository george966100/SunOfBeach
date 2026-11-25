#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void HANNAH(char c[]){
    int i = 0;
// go through every character until string end
    while(c[i] != '\0'){
        c[i] = tolower((unsigned char)c[i]);
        i++;
    }
}

// tokenize: split input text into words (only alphabet letters)
char** tokenize(char text[], int *out){
    *out = 0;
    char** words = malloc(sizeof(char*) * 50);
    if(words == NULL){
        return NULL;
    }

    int wordStart = -1;
    int wordCount = 0;
    
// loop through each character of input text
    for(int i=0; text[i]!='\0'; i++){
        if(isalpha(text[i])){
            if(wordStart == -1){
                wordStart = i;
            }
        }else{
    // meet non-alphabet character, finish current word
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
// handle the last word at end of string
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
// save total word count to out variable
    *out = wordCount;
    return words;
}
