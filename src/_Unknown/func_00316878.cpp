#include "common.h"

// The $I stub of func_00315A20's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_00315A20): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_00315A20(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_00316878", func_00316878__Fv);
#ifdef SKIP_ASM
void func_00316878()
{
    func_00315A20(1, 0xFFFF);
}
#endif
