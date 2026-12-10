#include "common.h"

// The $D stub of func_00393048's unit (its $I stub is _Unknown/func_003970F8): it runs the destruction half.
// Unnamed (src/_Unknown/func_00393048): its second argument is compared with 0xFFFF, the first is a flag.
void func_00393048(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_00397118", func_00397118__Fv);
#ifdef SKIP_ASM
void func_00397118()
{
    func_00393048(0, 0xFFFF);
}
#endif
