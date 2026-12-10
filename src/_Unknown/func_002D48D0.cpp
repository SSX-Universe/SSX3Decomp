#include "common.h"

// The $I stub of func_002D40C0's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_002D40C0): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002D40C0(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_002D48D0", func_002D48D0__Fv);
#ifdef SKIP_ASM
void func_002D48D0()
{
    func_002D40C0(1, 0xFFFF);
}
#endif
