#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BC930", func_003BC930);
#ifdef SKIP_ASM
void func_003BECA0();
void func_003BED30();
void func_003BF0F0();
extern void (*D_0050C840[])();
extern void (*D_0050C844[])();
extern void (*D_0050C848[])();

void func_003BC930()
{
    D_0050C840[0] = func_003BECA0;
    D_0050C844[0] = func_003BED30;
    D_0050C848[0] = func_003BF0F0;
}
#endif
