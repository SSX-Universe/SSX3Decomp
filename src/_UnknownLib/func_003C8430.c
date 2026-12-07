#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8430", func_003C8430);
#ifdef SKIP_ASM
void func_003C8468(int voice);
extern void (*D_00515B48[])(int voice);

void func_003C8430(int voice)
{
    func_003C8468(voice);
    D_00515B48[0](voice);
}
#endif
