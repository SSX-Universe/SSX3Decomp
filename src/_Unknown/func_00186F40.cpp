#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00186F40", func_00186F40__Fv);
#ifdef SKIP_ASM
// Whether the memory card manager reports a critical error (once cFEStateMemCard::mStage is at least 4). Passed as a
// callback by func_00186A08.
bool func_00186F40()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (cFEStateMemCard::mStage >= 4 && manager->hasCardStatusCriticalError()) {
        return true;
    }
    return false;
}
#endif
