#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("_Unknown/cAppMan_wakeup", wakeup__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::wakeup()
{
    ExecutionMan->wakeup();
}
#endif
