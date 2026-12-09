#include "common.h"

extern "C" int func_003F6B80(void);

INCLUDE_ASM("_Unknown/func_00266F08", func_00266F08);
#ifdef SKIP_ASM
// Whether the VoIP session is up (func_003F6B80), 0 without one (unnamed; unmangled so it is not one of the voipman.h functions).
extern "C" int func_00266F08(void* voip)
{
    if (*static_cast<int*>(voip) != 0)
        return func_003F6B80();
    return 0;
}
#endif
