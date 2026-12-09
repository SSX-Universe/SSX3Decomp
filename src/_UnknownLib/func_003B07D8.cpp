#include "common.h"

// Unnamed (see docs/unnamed_symbols.md): the movie library's helper that takes a flag and a mask.
void func_003B0770(int flag, int mask);

INCLUDE_ASM("_UnknownLib/func_003B07D8", func_003B07D8__Fv);
#ifdef SKIP_ASM
// Unnamed: calls func_003B0770 with the flag cleared and every mask bit.
void func_003B07D8()
{
    func_003B0770(0, 0xFFFF);
}
#endif
