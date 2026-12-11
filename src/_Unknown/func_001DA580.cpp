#include "common.h"

INCLUDE_ASM("_Unknown/func_001DA580", func_001DA580);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance lexicographical_compare__H2ZPCcZPCc_X01X01X11X11_b (named at 0x002126C0); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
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
