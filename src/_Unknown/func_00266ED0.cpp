#include "common.h"

void func_00266E30(void*);
void func_00266E88(void*);

INCLUDE_ASM("_Unknown/func_00266ED0", func_00266ED0);
#ifdef SKIP_ASM
// Picks between two helpers on the word at +4 of its argument (unnamed; no caller found in C).
extern "C" void func_00266ED0(void* obj)
{
    if (static_cast<int*>(obj)[1] != 0)
        func_00266E88(obj);
    else
        func_00266E30(obj);
}
#endif
