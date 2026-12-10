#include "common.h"
#include "ctype.h"

INCLUDE_ASM("_UnknownLib/func_003AF378", func_003AF378__FPCcT0);
#ifdef SKIP_ASM
static inline int toLower(int c)
{
    if ((_ctype_ + 1)[c] & 1) {
        return c + 0x20;
    }
    return c;
}

// Compares two strings ignoring case (MyStrCmpi in DevvyDont's decomp; name kept func_). Quirk: the differences are
// summed, and once a string ends the raw difference of the last characters is returned.
int func_003AF378(const char* lhs, const char* rhs)
{
    int i;
    int diff;
    diff = 0;
    i = 0;
    while (lhs[i] != 0 && rhs[i] != 0) {
        diff += toLower(lhs[i]) - toLower(rhs[i]);
        if (diff != 0) {
            return diff;
        }
        i++;
    }
    return lhs[i] - rhs[i];
}
#endif
