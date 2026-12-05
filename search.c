#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

#define MAX_DOC 1000
#define INITIAL_TERMS 1000
#define MAX_WORD_LENGTH 51
#define MAX_PATH_LENGTH 300
#define MAX_QUERY_LENGTH 500

/* C: one word and its frequency in each document */
struct Term {
    char word[MAX_WORD_LENGTH];
    int frequency[MAX_DOC];
};

/* A: information about each document */
struct Document {
    char filename[MAX_PATH_LENGTH];
    int wordCount;
};

/* D: one search result */
struct Result {
    int docID;
    int score;
};

struct Term *indexTerms = NULL;
int termCapacity = 0;
struct Document documents[MAX_DOC];

int termCount = 0;
int documentCount = 0;


/* C: find a word in the index */
int findTerm(const char *word)
{
    for (int i = 0; i < termCount; i++) {
        if (strcmp(indexTerms[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}

int expandIndex(void)
{
    int newCapacity;

    if (termCapacity == 0) {
        newCapacity = INITIAL_TERMS;
    } else {
        if (termCapacity > INT_MAX / 2) {
            printf("Error: index capacity is too large.\n");
            return 0;
        }

        newCapacity = termCapacity * 2;
    }

    /* Check the allocation size before multiplying */
    if ((size_t)newCapacity > SIZE_MAX / sizeof(struct Term)) {
        printf("Error: allocation size is too large.\n");
        return 0;
    }

    struct Term *temp = realloc(
        indexTerms,
        (size_t)newCapacity * sizeof(struct Term)
    );

    if (temp == NULL) {
        printf("Error: not enough memory for the index.\n");
        return 0;
    }

    indexTerms = temp;
    termCapacity = newCapacity;

    return 1;
}

/* C: add one occurrence of a word */
int addToIndex(const char *word, int docID)
{
    if (word == NULL || word[0] == '\0') {
        return 0;
    }

    if (strlen(word) >= MAX_WORD_LENGTH) {
        return 0;
    }

    if (docID < 0 || docID >= MAX_DOC) {
        return 0;
    }

    int position = findTerm(word);

    if (position != -1) {
        if (indexTerms[position].frequency[docID] == INT_MAX) {
            printf("Error: word frequency is too large.\n");
            return 0;
        }

        indexTerms[position].frequency[docID]++;
        return 1;
    }

    if (termCount >= termCapacity) {
        if (expandIndex() == 0) {
        return 0;
        }
    }

/* Newly allocated memory is not automatically zero */
    for (int j = 0; j < MAX_DOC; j++) {
        indexTerms[termCount].frequency[j] = 0;
    }

    strcpy(indexTerms[termCount].word, word);
    indexTerms[termCount].frequency[docID] = 1;
    termCount++;

    return 1;
}


/* C: get a word's frequency in a document */
int getFrequency(const char *word, int docID)
{
    if (word == NULL || docID < 0 || docID >= MAX_DOC) {
        return -1;
    }

    int position = findTerm(word);

    if (position == -1) {
        return 0;
    }

    return indexTerms[position].frequency[docID];
}


/* C: clear the index */
void clearIndex(void)
{
    free(indexTerms);

    indexTerms = NULL;
    termCapacity = 0;
    termCount = 0;
    documentCount = 0;
}


/* A and B:
   Read one file, convert letters to lowercase,
   and send each word to C's index. */
int readDocument(const char *filename, int docID)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Cannot open: %s\n", filename);
        return 0;
    }

    char word[MAX_WORD_LENGTH];
    int length = 0;
    int ch;

    documents[docID].wordCount = 0;

    while ((ch = fgetc(file)) != EOF) {
        if (isalpha((unsigned char)ch)) {
            if (length >= MAX_WORD_LENGTH - 1) {
                printf("Error: word too long in %s\n", filename);
                fclose(file);
                return 0;
            }

            word[length] = (char)tolower((unsigned char)ch);
            length++;
        } else {
            if (length > 0) {
                word[length] = '\0';

                if (addToIndex(word, docID) == 0) {
                    fclose(file);
                    return 0;
                }

                documents[docID].wordCount++;
                length = 0;
            }
        }
    }

    if (ferror(file)) {
        printf("Error reading: %s\n", filename);
        fclose(file);
        return 0;
    }

    /* Handle the last word if there is no separator at the end */
    if (length > 0) {
        word[length] = '\0';

        if (addToIndex(word, docID) == 0) {
            fclose(file);
            return 0;
        }

        documents[docID].wordCount++;
    }

    fclose(file);
    return 1;
}


/* A: load paths from a text file, one path per line */
int loadCollection(const char *listName)
{
    FILE *list = fopen(listName, "r");

    if (list == NULL) {
        printf("Cannot open document list.\n");
        return 0;
    }

    char filename[MAX_PATH_LENGTH];

    clearIndex();

    while (fgets(filename, sizeof(filename), list) != NULL) {
        int length = (int)strlen(filename);

        /* Detect a line that does not fit in the array */
        if (length == MAX_PATH_LENGTH - 1 &&
            filename[length - 1] != '\n') {
            printf("Error: document path is too long.\n");
            fclose(list);
            clearIndex();
            return 0;
        }

        /* Remove the newline characters */
        while (length > 0 &&
               (filename[length - 1] == '\n' ||
                filename[length - 1] == '\r')) {
            length--;
            filename[length] = '\0';
        }

        if (length == 0) {
            continue;
        }

        int duplicate = 0;

        for (int i = 0; i < documentCount; i++) {
            if (strcmp(documents[i].filename, filename) == 0) {
            duplicate = 1;
            break;
            }
        }

        if (duplicate == 1) {
            printf("Skipped duplicate file: %s\n", filename);
            continue;
        }

        if (documentCount >= MAX_DOC) {
            printf("Error: too many documents.\n");
            fclose(list);
            clearIndex();
            return 0;
        }

        if (readDocument(filename, documentCount) == 0) {
            fclose(list);
            clearIndex();
            return 0;
        }

        strcpy(documents[documentCount].filename, filename);
        documentCount++;
    }

    if (ferror(list)) {
        printf("Error reading document list.\n");
        fclose(list);
        clearIndex();
        return 0;
    }

    fclose(list);

    if (documentCount == 0) {
        printf("No documents were loaded.\n");
        return 0;
    }
    printf("Loaded %d documents.\n", documentCount);
    return 1;
}


/* Show collection and index statistics */
void showStatistics(void)
{
    int totalWords = 0;
    int postingCount = 0;

    for (int i = 0; i < documentCount; i++) {
        totalWords += documents[i].wordCount;

        printf("Doc %d: %s, words: %d\n",
               i,
               documents[i].filename,
               documents[i].wordCount);
    }

    for (int i = 0; i < termCount; i++) {
        for (int j = 0; j < documentCount; j++) {
            if (indexTerms[i].frequency[j] > 0) {
                postingCount++;
            }
        }
    }

    printf("Documents: %d\n", documentCount);
    printf("Total words: %d\n", totalWords);
    printf("Unique words: %d\n", termCount);
    printf("Posting entries: %d\n", postingCount);
}


/* D: sort by score; use document ID to break ties */
void sortResults(struct Result results[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int swapNeeded = 0;

            if (results[j].score < results[j + 1].score) {
                swapNeeded = 1;
            } else if (results[j].score == results[j + 1].score &&
                       results[j].docID > results[j + 1].docID) {
                swapNeeded = 1;
            }

            if (swapNeeded == 1) {
                struct Result temp = results[j];
                results[j] = results[j + 1];
                results[j + 1] = temp;
            }
        }
    }
}


/* Process a query, calculate scores and show the top 10 */
void searchDocuments(const char query[])
{
    struct Result results[MAX_DOC];

    if (termCount == 0) {
    printf("The index contains no searchable words.\n");
    return;
    }

    int *usedTerms = calloc((size_t)termCount, sizeof(int));

    if (usedTerms == NULL) {
    printf("Error: not enough memory for the query.\n");
    return;
    }

    char word[MAX_WORD_LENGTH];
    int length = 0;
    int queryWordCount = 0;

    for (int i = 0; i < documentCount; i++) {
        results[i].docID = i;
        results[i].score = 0;
    }

    /* Include the final '\0' so the last word is processed */
    for (int i = 0; ; i++) {
        unsigned char ch = (unsigned char)query[i];

            if (isalpha(ch)) {
                if (length >= MAX_WORD_LENGTH - 1) {
                    printf("Error: query word is too long.\n");
                    free(usedTerms);
                    return;
                }

                word[length] = (char)tolower(ch);length++;
                } else {
                    if (length > 0) {
                        word[length] = '\0';
                        queryWordCount++;

                        int position = findTerm(word);

                            if (position != -1) {
                                if (usedTerms[position] == 0) {
                                    for (int j = 0; j < documentCount; j++) {
                                        results[j].score += indexTerms[position].frequency[j];
                                    }

                        usedTerms[position] = 1;
                    }
                }

                length = 0;
            }
        }

    if (ch == '\0') {
        break;
    }
}

    if (queryWordCount == 0) {
        printf("Please enter at least one word.\n");
        free(usedTerms);
        return;
    }

    sortResults(results, documentCount);

    FILE *report = fopen("report.txt", "a");

    if (report == NULL) {
        printf("Warning: could not save the report.\n");
    } else {
        fprintf(report, "\nQuery: %s\n", query);
    }

    printf("\nRank | Document | Score\n");

    int shown = 0;

    for (int i = 0; i < documentCount && shown < 10; i++) {
        if (results[i].score > 0) {
            int id = results[i].docID;
            shown++;

            printf("%d | %s | %d\n",
                   shown,
                   documents[id].filename,
                   results[i].score);

            if (report != NULL) {
                fprintf(report, "%d | %s | %d\n",
                        shown,
                        documents[id].filename,
                        results[i].score);
            }
        }
    }

    if (shown == 0) {
        printf("No matching documents.\n");

        if (report != NULL) {
            fprintf(report, "No matching documents.\n");
        }
    }

    if (report != NULL) {
        fclose(report);
    }
    free(usedTerms);
}


/* Read a line and reject input that is too long */
int readInput(char text[], int capacity)
{
    if (fgets(text, capacity, stdin) == NULL) {
        return 0;
    }

    int length = (int)strlen(text);

    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard the rest of the input line */
    }

    printf("Input is too long.\n");
    return -1;
}


int main(void)
{
    char listName[MAX_PATH_LENGTH];
    char choice[20];
    char query[MAX_QUERY_LENGTH];

    printf("Enter document list filename: ");

    if (readInput(listName, sizeof(listName)) != 1) {
        return 1;
    }

    if (loadCollection(listName) == 0) {
        return 1;
    }

    while (1) {
        printf("\n1. Search\n");
        printf("2. Show statistics\n");
        printf("0. Exit\n");
        printf("Choice: ");

        int inputResult = readInput(choice, sizeof(choice));

        if (inputResult == 0) {
            break;
        }

        if (inputResult == -1) {
            continue;
        }

        if (strcmp(choice, "1") == 0) {
            printf("Enter query: ");

            if (readInput(query, sizeof(query)) == 1) {
                searchDocuments(query);
            }
        } else if (strcmp(choice, "2") == 0) {
            showStatistics();
        } else if (strcmp(choice, "0") == 0) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    clearIndex();
    return 0;
}