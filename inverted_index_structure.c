#include<string.h>
#include<stdio.h>

#define MAX_DOC 101
#define MAX_WORD_LENGTH 51
#define MAX_TERMS 1001

struct Term {
    char word[MAX_WORD_LENGTH];  
    int frequency[MAX_DOC]; 
};

struct Term indexTerms[MAX_TERMS] = {0};

int termCount = 0;


int findTerm(const char *word)
{
    for (int i = 0; i < termCount; i++) {
        if (strcmp(indexTerms[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}                                       //find the word or not

int addToIndex(const char *word, int docID)
{
    if (word == NULL) {
        printf("Error: missing word.\n");
        return 0;
    }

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

    if (position != -1) {                                      //add frequency
        indexTerms[position].frequency[docID]++;
        return 1;
    }

    if (termCount >= MAX_TERMS) {
        printf("Error: index is full.\n");
        return 0;
    }

    strcpy(indexTerms[termCount].word, word);               //new words
    indexTerms[termCount].frequency[docID] = 1;

    termCount++;

    return 1;
}

void displayIndex(void)
{
    printf("\n--- Inverted Index ---\n");

    for (int i = 0; i < termCount; i++) {
        printf("%s:", indexTerms[i].word);

        for (int j = 0; j < MAX_DOC; j++) {
            if (indexTerms[i].frequency[j] > 0) {
                printf(" [Doc %d: %d]",
                       j, indexTerms[i].frequency[j]);
            }
        }

        printf("\n");
    }

    printf("Unique terms: %d\n", termCount);
}

int getFrequency(const char *word, int docID)
{
    if (word == NULL) {
        return -1;
    }

    if (docID < 0 || docID >= MAX_DOC) {
        return -1;
    }

    int position = findTerm(word);

    if (position == -1) {
        return 0;
    }

    return indexTerms[position].frequency[docID];
}

void clearIndex(void)
{
    for (int i = 0; i < termCount; i++) {
        indexTerms[i].word[0] = '\0';

        for (int j = 0; j < MAX_DOC; j++) {
            indexTerms[i].frequency[j] = 0;
        }
    }

    termCount = 0;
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

    if (!addToIndex("apple", 2)) {
        success = 0;
    }

    if (!addToIndex("banana", 2)) {
        success = 0;
    }

    if (!addToIndex("orange", 2)) {
        success = 0;
    }

    displayIndex();
    printf("\napple in Doc 1: %d\n",
       getFrequency("apple", 1));

    printf("banana in Doc 2: %d\n",
       getFrequency("banana", 2));

    printf("orange in Doc 1: %d\n",
       getFrequency("orange", 1));

    printf("missing word: %d\n",
       getFrequency("grape", 1));



    if (success == 0) {
        printf("Some words could not be added.\n");
        return 1;
    }

    printf("\nAfter clearing:\n");
    clearIndex();
    displayIndex();
    printf("\nAdd apple again:\n");
    addToIndex("apple", 1);
    displayIndex();

    return 0;
}
