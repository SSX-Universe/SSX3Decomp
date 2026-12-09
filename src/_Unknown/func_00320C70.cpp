#include "common.h"

extern "C" void func_00321188(int a, int b, int c, int d);

INCLUDE_ASM("_Unknown/func_00320C70", func_00320C70);
#ifdef SKIP_ASM
// Forwards the object's first two words and its two arguments to func_00321188 (unnamed; the class is not known).
extern "C" void func_00320C70(int* self, int a, int b)
{
    func_00321188(self[1], self[0], a, b);
}
#endif
