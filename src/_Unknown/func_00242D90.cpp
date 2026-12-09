#include "common.h"

INCLUDE_ASM("_Unknown/func_00242D90", func_00242D90);
#ifdef SKIP_ASM
// std::lexicographical_compare on two char ranges (unnamed; a second copy of func_002126C0).
extern "C" bool func_00242D90(const char* first1, const char* last1, const char* first2, const char* last2)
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
