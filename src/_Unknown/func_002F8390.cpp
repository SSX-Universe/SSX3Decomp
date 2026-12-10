#include "common.h"

// The $D stub of func_002F6B88's unit: it runs the destruction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_002F6B88): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002F6B88(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_002F8390", func_002F8390__Fv);
#ifdef SKIP_ASM
void func_002F8390()
{
    func_002F6B88(0, 0xFFFF);
}
#endif
