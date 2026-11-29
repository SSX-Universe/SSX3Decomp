#include "common.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00266DF8", func_00266DF8__FPv);
#ifdef SKIP_ASM
// The object starts with a flag that is set while there is something to shut down.
void func_00266DF8(void* object)
{
    int* active = static_cast<int*>(object);
    if (*active) {
        func_003F6AF0();
        *active = 0;
    }
}
#endif
