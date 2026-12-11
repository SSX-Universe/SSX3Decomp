#include "common.h"

INCLUDE_ASM("_Unknown/func_00242DF8", func_00242DF8);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance __lexicographical_compare_3way__H2ZPCcZPCc_X01X01X11X11_i (named at 0x00212728); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
template <class InputIterator1, class InputIterator2>
int __lexicographical_compare_3way(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2,
                                   InputIterator2 last2)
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

template int __lexicographical_compare_3way(const char* first1, const char* last1, const char* first2,
                                            const char* last2);
#endif
