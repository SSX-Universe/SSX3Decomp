#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintsavefile.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_00187360", callbackConfirmNoFreeBlocks__15cFEStateMemCard);
#ifdef SKIP_ASM
// Reports that the memory card has no room for a profile, with the space needed and the card it is for, and offers
// a retry.
void cFEStateMemCard::callbackConfirmNoFreeBlocks()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    cBE::getBE()->getInterface(kInt_Save);
    mInstance->mPopupType = 20;
    int size = manager->mpMemCard->SpaceRequired(cBESaveInterface::getSaveProfileSize());
    unsigned short message[800];
    unsigned short deviceName[16];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMNoSpaceStartPS2"), deviceName, size);
    mInstance->getPopup(message, false, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_MEMOVRetry"), 1);
    mInstance->mStatusPopup->setDefaultButton(1);
}
#endif
