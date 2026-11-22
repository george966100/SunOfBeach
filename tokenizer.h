#ifndef TOKENIZER_H
#define TOKENIZER_H

void HANNAH(char c[]);
char** ZIHAN(char text[], int *out);
void WANG(char** tokens, int count);
char* load(char* pfile);
char** process_document(char* filename, int *tokenCount);

#endif