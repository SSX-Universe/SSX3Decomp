#include "common.h"
// The $I stub of func_003A3F48's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (ui/uivector): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_003A3F48(int unknown1, int unknown2);

INCLUDE_ASM("ui/uivector_tail", func_003A6648__Fv);
#ifdef SKIP_ASM
void func_003A6648()
{
    func_003A3F48(1, 0xFFFF);
}
#endif

// The $D stub of func_003A3F48's unit: it runs the destruction half of that unit's static initialiser.
// Unnamed (ui/uivector): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_003A3F48(int unknown1, int unknown2);

INCLUDE_ASM("ui/uivector_tail", func_003A6668__Fv);
#ifdef SKIP_ASM
void func_003A6668()
{
    func_003A3F48(0, 0xFFFF);
}
#endif
