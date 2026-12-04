#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00186F40", callbackAcknowledgeCardStatusChange__15cFEStateMemCard);
#ifdef SKIP_ASM
// Whether the memory card manager reports a critical error (once mStage is at least 4). The constructor installs it
// as the manager's callbackAcknowledgeCardStatusChange.
bool cFEStateMemCard::callbackAcknowledgeCardStatusChange()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mStage >= 4 && manager->hasCardStatusCriticalError()) {
        return true;
    }
    return false;
}
#endif
