#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "fe/festatelodge.h"
#include "bx/hashname.h"
#include "be/beintplayer.h"
#include "be/be.h"

INCLUDE_ASM("_Unknown/cFEStateLodge_onCreateScreen", onCreateScreen__13cFEStateLodge);
#ifdef SKIP_ASM
// Cleared when the lodge opens (unnamed; see docs/unnamed_symbols.md).
extern int D_00441B14[]; // unsized: it is not in small data

void cFEStateLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("28lodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCheatCharID = players->getPlayerCheatCharID(mUserNum);
    D_00441B14[0] = 0;
    cAudioInterface::bxAudio()->func_0028F140(1);

    bToNextState = false;
    mPathToSaveProfile = 0x12;
    mbIsYesOrNo = false;
}
#endif
