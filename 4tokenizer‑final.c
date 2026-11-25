#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
void WANG(char** tokens, int count);

void HANNAH(char c[])
{
    int i = 0;
    while (c[i] != '\0')
    {
        c[i] = tolower((unsigned char)c[i]);
        i++;
    }
}

char** ZIHAN(char text[], int *out)
{
    *out = 0;
    int wordCount = 0;
    int wordStart = -1;
    
    // 1st loop: count total words
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)text[i]))
        {
            if (wordStart == -1)
            {
                wordStart = i;
            }
        }
        else
        {
            if (wordStart != -1)
            {
                wordCount++;
                wordStart = -1;
            }
        }
    }
    // handle last word at end of string
    if (wordStart != -1)
    {
        wordCount++;
    }

    if (wordCount == 0)
    {
        *out = 0;
        return NULL;
    }
    
// allocate array for word pointers
    char** words = malloc(sizeof(char*) * wordCount);
    if (words == NULL)
    {
        *out = 0;
        return NULL;
    }
    
    wordStart = -1;
    int idx = 0;
    
    // 2nd loop: extract and copy each word
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)text[i]))
        {
            if (wordStart == -1)
            {
                wordStart = i;
            }
        }
        else
        {
            if (wordStart != -1)
            {
                int len = i - wordStart;
                words[idx] = malloc(len + 1);
                if (words[idx] == NULL)
                {
                    WANG(words, idx);
                    *out = 0;
                    return NULL;
                }
                for (int k = 0; k < len; k++)
                {
                    words[idx][k] = text[wordStart + k];
                }
                words[idx][len] = '\0';
                idx++;
                wordStart = -1;
            }
        }
    }
    if (wordStart != -1)
    {
        int len = 0;
        int pos = wordStart;
        while (text[pos] != '\0' && isalpha((unsigned char)text[pos]))
        {
            len++;
            pos++;
        }
        words[idx] = malloc(len + 1);
        for (int k = 0; k < len; k++)
        {
            words[idx][k] = text[wordStart + k];
        }
        words[idx][len] = '\0';
        idx++;
    }

    *out = wordCount;
    return words;
}

void WANG(char** tokens, int count)
{
    if (tokens == NULL)
        return;
    for (int i = 0; i < count; i++)
    {
        free(tokens[i]);
    }
    free(tokens);
}

// load: read text content from file
char* load(char* pfile)
{
    FILE* file = fopen(pfile, "r");
    if (file == NULL)
    {
        return NULL;
    }
    char* buffer = malloc(100000);
    if (buffer == NULL)
    {
        fclose(file);
        return NULL;
    }
    long readLen = fread(buffer, 1, 100000, file);
    buffer[readLen] = '\0';
    fclose(file);
    return buffer;
}

char** process_document(char* filename, int *tokenCount)
{
    *tokenCount = 0;
    char* textBuf = load(filename);
    if (textBuf == NULL)
    {
        return NULL;
    }
    HANNAH(textBuf);
    char** tokens = ZIHAN(textBuf, tokenCount);
    free(textBuf);
    return tokens;
}

int main(void)
{
    int count;
    char testStr[] = "HELLO!! World,, This IS a TEST!!";
    HANNAH(testStr);
    char** res = ZIHAN(testStr, &count);

    printf("Token count = %d\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("%s\n", res[i]);
    }
    WANG(res, count);

    return 0;
}
