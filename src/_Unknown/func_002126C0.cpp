#include "common.h"

INCLUDE_ASM("_Unknown/func_002126C0", lexicographical_compare__H2ZPCcZPCc_X01X01X11X11_b);
#ifdef SKIP_ASM
// The SGI STL algorithm, instantiated for char ranges (its out-of-line linkonce copy; copies of it are in other units).
template <class InputIterator1, class InputIterator2>
bool lexicographical_compare(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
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

template bool lexicographical_compare(const char* first1, const char* last1, const char* first2, const char* last2);
#endif
