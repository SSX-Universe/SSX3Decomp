// descriptive file name: the deferred tail of dynamicmem.cpp (template copies, static initialiser stubs), emitted after the inline/ copies; same translation unit as dynamicmem.cpp
#include "common.h"

// The $I stub of dynamicmem.cpp: it runs the construction half of that unit's static initialiser.
// Unnamed (bx/dynamicmem_tail): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_00320550(int unknown1, int unknown2);

INCLUDE_ASM("bx/dynamicmem_tail2", func_00320B28__Fv);
#ifdef SKIP_ASM
void func_00320B28()
{
    func_00320550(1, 0xFFFF);
}
#endif

// The $D stub: it runs the destruction half of the static initialiser.

INCLUDE_ASM("bx/dynamicmem_tail2", func_00320B48__Fv);
#ifdef SKIP_ASM
void func_00320B48()
{
    func_00320550(0, 0xFFFF);
}
#endif
