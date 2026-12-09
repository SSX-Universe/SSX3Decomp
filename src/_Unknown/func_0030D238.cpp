#include "common.h"

INCLUDE_ASM("_Unknown/func_0030D238", func_0030D238);
#ifdef SKIP_ASM
// Stores its two arguments in the first two words of the object.
extern "C" void func_0030D238(int* self, int a, int b)
{
    self[0] = a;
    self[1] = b;
}
#endif
