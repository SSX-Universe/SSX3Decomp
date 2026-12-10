#include "common.h"

// The $I stub of func_002FA640's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_002FA640): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002FA640(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_002FAE18", func_002FAE18__Fv);
#ifdef SKIP_ASM
void func_002FAE18()
{
    func_002FA640(1, 0xFFFF);
}
#endif
