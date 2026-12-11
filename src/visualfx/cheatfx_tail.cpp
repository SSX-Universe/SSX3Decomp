// descriptive file name: the deferred tail of cheatfx.cpp (template copies, static initialiser stubs), emitted after the inline/ copies; same translation unit as cheatfx.cpp
#include "common.h"

// The $I stub of func_002F6B88's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (func_002F6B88): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002F6B88(int unknown1, int unknown2);

INCLUDE_ASM("visualfx/cheatfx_tail", func_002F8370__Fv);
#ifdef SKIP_ASM
void func_002F8370()
{
    func_002F6B88(1, 0xFFFF);
}
#endif

// The $D stub: it runs the destruction half of the static initialiser.

INCLUDE_ASM("visualfx/cheatfx_tail", func_002F8390__Fv);
#ifdef SKIP_ASM
void func_002F8390()
{
    func_002F6B88(0, 0xFFFF);
}
#endif
