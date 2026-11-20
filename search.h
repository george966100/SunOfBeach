#ifndef SEARCH_H
#define SEARCH_H

#include <stddef.h>

typedef struct {
    size_t document_id;
    size_t frequency;
} SearchPosting;

typedef struct {
    size_t document_id;
    size_t score;
} SearchResult;

/* Each posting contains the frequency of one query term in one document.
   Document IDs start at 0 and must be smaller than document_count.
   results must have room for document_count entries.
   Returns the number of ranked results. */
size_t rank_search_results(const SearchPosting *postings, size_t posting_count,
                           SearchResult *results, size_t document_count);

#endif