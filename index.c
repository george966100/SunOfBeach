#include<stdio.h>

int readBFile(const char *filename){
    FILE *file = fopen(filename, "r");

    if(file ==NULL){
        printf("Error opening file: %s\n", filename);
        return 0;
    }


    char line[1024];

    while(fgets(line, sizeof(line), file)){
    printf("%s", line);

    }

    int success =! ferror(file);

    if(!success){
   perror("Cannot read file");

    }
    fclose(file);
    return success;


}

int main(void){
    int result = readBFile("processed.txt");

    if(result == 1){
        return 0;
    }
    else{
        return 1;

    }

}