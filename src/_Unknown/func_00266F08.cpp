#include "common.h"

extern "C" int IopRpcVoipIsActive(void);

INCLUDE_ASM("_Unknown/func_00266F08", voipIsActive);
#ifdef SKIP_ASM
// Whether the VoIP session is up (IopRpcVoipIsActive), 0 without one (unnamed; unmangled so it is not one of the voipman.h functions).
extern "C" int voipIsActive(void* voip)
{
    if (*static_cast<int*>(voip) != 0)
        return IopRpcVoipIsActive();
    return 0;
}
#endif
