#include "common.h"

// The $I stub of func_00320550's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_00320550): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_00320550(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_00320B28", func_00320B28__Fv);
#ifdef SKIP_ASM
void func_00320B28()
{
    func_00320550(1, 0xFFFF);
}
#endif
