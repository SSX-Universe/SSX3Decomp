#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_002D4008", compareItems__FPCvT0);
#ifdef SKIP_ASM
// cMenu::sortItems' qsort comparator: compares the two items with the function sortItems was given.
int compareItems(const void* a, const void* b)
{
    return gpMenuSortCompare(*static_cast<cMenuItem* const*>(a), *static_cast<cMenuItem* const*>(b));
}
#endif
