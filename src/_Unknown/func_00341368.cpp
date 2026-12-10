#include "common.h"

// The $I stub of func_003400D8's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_003400D8): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_003400D8(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_00341368", func_00341368__Fv);
#ifdef SKIP_ASM
void func_00341368()
{
    func_003400D8(1, 0xFFFF);
}
#endif
