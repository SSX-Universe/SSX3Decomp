#ifndef UTIL_MERGESORT_H
#define UTIL_MERGESORT_H

#include "common.h"

// The recursive merge step behind mergesort (PSP template names).
template <class RandomIt, class Compare>
void mergesort__(RandomIt first, RandomIt last, RandomIt result, const Compare& comp);

// Sorts [first, last) into result; result is also the recursion's work space.
template <class RandomIt, class Compare>
void mergesort(RandomIt first, RandomIt last, RandomIt result, const Compare& comp)
{
    int count = last - first;
    if (count > 1) {
        mergesort__(first, last, result, comp);
    } else if (count == 1) {
        *result = *first;
    }
}

#endif /* UTIL_MERGESORT_H */
