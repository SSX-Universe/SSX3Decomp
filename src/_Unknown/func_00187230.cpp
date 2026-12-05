#include "common.h"
#include "fe/festatememcard.h"
#include "main/ssxapp.h"
#include "main/memcard.h"

INCLUDE_ASM("_Unknown/func_00187230", callbackSysRecheckFile__15cFEStateMemCard);
#ifdef SKIP_ASM
// Starts the file checks over: clears the stage and the missing-file and free-space results, then reads the
// settings file again.
void cFEStateMemCard::callbackSysRecheckFile()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mStage = 0;
    mInstance->mMissingSavedFileTypeFlags = -1;
    mInstance->mFreespaceCheckDone = false;
    manager->readSetFileType(kMCFileType_Settings);
}
#endif
