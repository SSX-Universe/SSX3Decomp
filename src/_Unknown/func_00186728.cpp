#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_00186728", onGainTransition__19cFEStateEventSelectb);

#ifdef SKIP_ASM
bool cFEStateEventSelect::onGainTransition(bool gained)
{
    return mMap.onGainTransition(gained);
}
#endif
