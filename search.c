#include "search.h"
#include <stdlib.h>

static int compare_results(const void *left, const void *right)
{
    const SearchResult *a = left;
    const SearchResult *b = right;

    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->document_id == b->document_id) {
        return 0;
    }
    return a->document_id < b->document_id ? -1 : 1;
}

size_t rank_search_results(const SearchPosting *postings, size_t posting_count,
                           SearchResult *results, size_t document_count)
{
    for (size_t id = 0; id < document_count; ++id) {
        results[id] = (SearchResult){id, 0};
    }

    for (size_t i = 0; i < posting_count; ++i) {
        size_t id = postings[i].document_id;
        results[id].score += postings[i].frequency;
    }

    size_t result_count = 0;
    for (size_t id = 0; id < document_count; ++id) {
        if (results[id].score > 0) {
            results[result_count++] = results[id];
        }
    }

    if (result_count > 1) {
        qsort(results, result_count, sizeof *results, compare_results);
    }
    return result_count;
}