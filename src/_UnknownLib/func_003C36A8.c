#include "common.h"

void func_003C35F8(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003C36A8", func_003C36A8);
#ifdef SKIP_ASM
int func_003C36A8(int unused, int value)
{
    func_003C35F8(value);
    return 0;
}
#endif
