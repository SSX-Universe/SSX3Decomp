#include "common.h"

INCLUDE_ASM("_Unknown/func_001DA5E8", func_001DA5E8);
#ifdef SKIP_ASM
// A three-way lexicographical comparison of the char ranges [first1, last1) and [first2, last2): -1 when the first is
// less, 1 when it is greater, 0 when they are equal. (The same code is in several units; the STL algorithm instance.)
extern "C" int func_001DA5E8(const char* first1, const char* last1, const char* first2, const char* last2)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2)
            return -1;
        if (*first2 < *first1)
            return 1;
        first1++;
        first2++;
    }
    if (first2 == last2)
        return first1 != last1;
    return -1;
}
#endif
