#include "common.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00266DF8", voipStop__FPv);
#ifdef SKIP_ASM
// The object starts with a flag that is set while there is something to shut down.
void voipStop(void* object)
{
    int* active = static_cast<int*>(object);
    if (*active) {
        IopRpcVoipStop();
        *active = 0;
    }
}
#endif
