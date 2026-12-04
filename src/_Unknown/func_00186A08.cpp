#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00186A08", __15cFEStateMemCardP9cUIEngine);

#ifdef SKIP_ASM
cFEStateMemCard::cFEStateMemCard(cUIEngine* engine) : cFEMemCard(engine, 2)
{
    mInstance = this;
    mProfileFile = 0;
    mStage = 0;
    mAutoLoadOn = true;
    mHashName = 1;
    mCard1Available = true;
    mTotalSpaceRequired = 0;
    mFreespaceCheckDone = false;
    mCard1Full = false;
    mCard1Error = false;
    mPopupType = 26;
    mMissingSavedFileTypeFlags = -1;
    mCard1MissingSavedFileTypeFlags = -1;
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->func_00244858(true);
    manager->func_00244848(true);
    manager->func_00244840(true);
    manager->callbackLoadReady = callbackLoadReady;
    manager->callbackFileNotFound = callbackFileNotFound;
    manager->callbackFileChecked = callbackFileChecked;
    manager->callbackSysRecheckFile = callbackSysRecheckFile;
    manager->callbackCardsChecked = callbackCardsChecked;
    manager->callbackConfirmFormat = func_00186C98;
    manager->callbackConfirmNoCards = func_00186D60;
    manager->callbackAcknowledgeCardStatusChange = callbackAcknowledgeCardStatusChange;
    manager->callbackConfirmNoFreeBlocks = callbackConfirmNoFreeBlocks;
    manager->func_00244850(false);
    manager->PollForFullCard(false);
}
#endif
