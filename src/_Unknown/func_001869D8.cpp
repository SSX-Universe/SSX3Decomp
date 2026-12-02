#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_001869D8", onUpdate__19cFEStateEventSelect);
#ifdef SKIP_ASM
void cFEStateEventSelect::onUpdate()
{
    cUIState::onUpdate();
    mMap.onUpdate();
}
#endif
