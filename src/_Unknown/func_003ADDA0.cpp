#include "common.h"

// The $I stub of func_003AD290's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/_Unknown/func_003AD290): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_003AD290(int unknown1, int unknown2);

INCLUDE_ASM("_Unknown/func_003ADDA0", func_003ADDA0__Fv);
#ifdef SKIP_ASM
void func_003ADDA0()
{
    func_003AD290(1, 0xFFFF);
}
#endif
