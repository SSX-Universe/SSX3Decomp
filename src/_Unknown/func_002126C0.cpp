#include "common.h"

INCLUDE_ASM("_Unknown/func_002126C0", func_002126C0);
#ifdef SKIP_ASM
// std::lexicographical_compare on two char ranges (unnamed): whether the first sorts before the second.
extern "C" bool func_002126C0(const char* first1, const char* last1, const char* first2, const char* last2)
{
    for (; first1 != last1 && first2 != last2; ++first1, ++first2) {
        if (*first1 < *first2) {
            return true;
        }
        if (*first2 < *first1) {
            return false;
        }
    }
    return first1 == last1 && first2 != last2;
}
#endif
