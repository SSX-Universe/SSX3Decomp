#include "common.h"
#include "fe/festatememcard.h"
#include "main/ssxapp.h"
#include "main/memcard.h"

INCLUDE_ASM("_Unknown/func_001871A8", callbackCardsChecked__15cFEStateMemCard);
#ifdef SKIP_ASM
// The card check is done: picks the first device, starts its file check and reads the settings file first.
void cFEStateMemCard::callbackCardsChecked()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->selectDevice(0);
    manager->setSelectedDevice();
    manager->SetState(kMCOverlay_InitFileCheckDevice);
    mStage = 0;
    mInstance->mMissingSavedFileTypeFlags = -1;
    mInstance->mFreespaceCheckDone = false;
    manager->readSetFileType(kMCFileType_Settings);
    mInstance->mType = 2;
}
#endif
