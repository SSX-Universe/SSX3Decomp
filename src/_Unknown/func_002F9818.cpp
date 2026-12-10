#include "common.h"

// The $I stub of func_002F9040's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_002F9040): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002F9040(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_002F9818", func_002F9818__Fv);
#ifdef SKIP_ASM
void func_002F9818()
{
    func_002F9040(1, 0xFFFF);
}
#endif
