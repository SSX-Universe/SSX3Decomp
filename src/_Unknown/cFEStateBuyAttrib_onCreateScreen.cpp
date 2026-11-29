#include "common.h"
#include "be/be.h"
#include "be/beintecon.h"
#include "be/belibrary.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_onCreateScreen", onCreateScreen__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
void cFEStateBuyAttrib::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("33buyattribs"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    mBank = econ->getMoney(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)));
    UnknownA8 = 0;
    mTotalCost = 0;
    updateTotalCost();
    updateLevels();
    updateCostPerLevel();
    updateExperienceDisplay();
    updateBank();
    cAudioInterface::bxAudio()->func_0028F140(3);
}
#endif
