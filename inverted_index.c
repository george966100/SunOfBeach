#include<string.h>
#include<stdio.h>

#define MAX_DOC 100
#define MAX_WORD_LENGTH 50
#define MAX_TERMS 1000

char words[MAX_TERMS][MAX_WORD_LENGTH];      //save different words

int frequency[MAX_DOC][MAX_TERMS] = {0};     //record the word1 appear how many times in doc
int termCount = 0;                           //how many differ words

int findTerm(const char *word)
{
    for (int i = 0; i < termCount; i++) {
        if (strcmp(words[i], word) == 0) {
            return i;
        }
    }

    return -1;
}                                          //find the word or not

int addToIndex(const char *word, int docID)   //recive the word or doc from before
{
    if (word == NULL) {
        printf("Error: missing word.\n");
        return 0;
    }                                       //check the word

    if (strlen(word) == 0 ||
        strlen(word) >= MAX_WORD_LENGTH) {
        printf("Error: invalid word length.\n");
        return 0;
    }

    if (docID < 0 || docID >= MAX_DOC) {
        printf("Error: invalid document ID.\n");
        return 0;
    }

    int position = findTerm(word);

    if (position != -1) {
        frequency[position][docID]++;
        return 1;
    }                                        //find the words and increase the frequeency

    if (termCount >= MAX_TERMS) {
        printf("Error: index is full.\n");
        return 0;
    }                                               //before the new words here, check the group is full or not
                                                
    strcpy(words[termCount], word);                 //save the new word here
    frequency[termCount][docID] = 1;

    termCount++;

    return 1;
}

void displayIndex(void)                               //display the index
{
    printf("\n--- Inverted Index ---\n");

    for (int i = 0; i < termCount; i++) {
        printf("%s:", words[i]);

        for (int j = 0; j < MAX_DOC; j++) {
            if (frequency[i][j] > 0) {
                printf(" [Doc %d: %d]",
                       j, frequency[i][j]);
            }
        }

        printf("\n");
    }

    printf("Unique terms: %d\n", termCount);
}


// Simulte the incoming files
int main(void)
{
    int success = 1;

    if (!addToIndex("apple", 1)) {
        success = 0;
    }

    if (!addToIndex("banana", 1)) {
        success = 0;
    }

    if (!addToIndex("apple", 1)) {
        success = 0;
    }

    if (!addToIndex("banana", 2)) {
        success = 0;
    }

    if (!addToIndex("orange", 2)) {
        success = 0;
    }

    displayIndex();

    if (success == 0) {
        printf("Some words could not be added.\n");
        return 1;
    }

    return 0;
}