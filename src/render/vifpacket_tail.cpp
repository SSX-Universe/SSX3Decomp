#include "common.h"
// Unnamed (render/vifpacket): its second argument is compared with 0xFFFF, the first is a flag.
void func_00393048(int unknown1, int unknown2);

INCLUDE_ASM("render/vifpacket_tail", func_003970F8__Fv);
#ifdef SKIP_ASM
void func_003970F8()
{
    func_00393048(1, 0xFFFF);
}
#endif

// The $D stub of func_00393048's unit (its $I stub is func_003970F8, above): it runs the destruction half.
// Unnamed (render/vifpacket): its second argument is compared with 0xFFFF, the first is a flag.
void func_00393048(int unknown1, int unknown2);

INCLUDE_ASM("render/vifpacket_tail", func_00397118__Fv);
#ifdef SKIP_ASM
void func_00397118()
{
    func_00393048(0, 0xFFFF);
}
#endif
