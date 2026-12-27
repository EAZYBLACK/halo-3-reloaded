#ifndef CSERIES_SORT_H
#define CSERIES_SORT_H

// Functions defined in tu/blamlibxbox/sort.cpp.

long bsearch_elements(const void *key_val, const void *base, long count, long element_size,
    long (*compare)(const void *, const void *, const void *), const void *compare_data);
extern "C" void shortsort_elements(char *first,char *last,unsigned int width,bool aligned);

void qsort_elements(void *base, unsigned int num, unsigned int element_size, bool (*compare)(const void *, const void *, const void *), const void *compare_data);

#endif // CSERIES_SORT_H
