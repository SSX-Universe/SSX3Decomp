#include "common.h"
#include "main/ssxapp.h"
#include "main/memcard.h"
#include "fe/fememcard.h"

INCLUDE_ASM("fe/fememcard", __10cFEMemCardP9cUIEnginei12tOVStateEnum);

INCLUDE_ASM("fe/fememcard", __10cFEMemCardP9cUIEnginei);

INCLUDE_ASM("fe/fememcard", func_001D5428);

INCLUDE_ASM("fe/fememcard", func_001D5460);

INCLUDE_ASM("fe/fememcard", initFEMemCard__10cFEMemCardi);

INCLUDE_ASM("fe/fememcard", func_001D58B8);

INCLUDE_ASM("fe/fememcard", func_001D59A0);

INCLUDE_ASM("fe/fememcard", func_001D5C28);

INCLUDE_ASM("fe/fememcard", func_001D5D78);

INCLUDE_ASM("fe/fememcard", func_001D5DF0);

INCLUDE_ASM("fe/fememcard", func_001D5F38__Fv);
#ifdef SKIP_ASM
void func_001D5F38() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D5F40);

INCLUDE_ASM("fe/fememcard", func_001D64C0);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackSaveSuccess);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackReadSuccess);

INCLUDE_ASM("fe/fememcard", func_001D68E8);

INCLUDE_ASM("fe/fememcard", func_001D69E0);

INCLUDE_ASM("fe/fememcard", func_001D6AD0);

INCLUDE_ASM("fe/fememcard", func_001D6C28);

INCLUDE_ASM("fe/fememcard", func_001D6D88);

INCLUDE_ASM("fe/fememcard", func_001D7010);

INCLUDE_ASM("fe/fememcard", func_001D7190);

INCLUDE_ASM("fe/fememcard", func_001D72A8);

INCLUDE_ASM("fe/fememcard", func_001D7318);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackConfirmFormatDone);

INCLUDE_ASM("fe/fememcard", func_001D7548);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackConfirmDelete);

INCLUDE_ASM("fe/fememcard", func_001D77E8);

INCLUDE_ASM("fe/fememcard", func_001D7998);

INCLUDE_ASM("fe/fememcard", func_001D7B18);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackFileExists);

INCLUDE_ASM("fe/fememcard", func_001D7D70);

INCLUDE_ASM("fe/fememcard", cFEMemCard_callbackDeleteDone);

INCLUDE_ASM("fe/fememcard", func_001D8020);

INCLUDE_ASM("fe/fememcard", func_001D8160);

INCLUDE_ASM("fe/fememcard", callbackDisplayNoCards__10cFEMemCard);

INCLUDE_ASM("fe/fememcard", func_001D8358);

INCLUDE_ASM("fe/fememcard", func_001D83A8);

INCLUDE_ASM("fe/fememcard", func_001D8530);

INCLUDE_ASM("fe/fememcard", func_001D8670);

INCLUDE_ASM("fe/fememcard", func_001D86A0);

INCLUDE_ASM("fe/fememcard", func_001D86B0);

INCLUDE_RODATA("fe/fememcard", D_004677A8);

INCLUDE_RODATA("fe/fememcard", D_004677B8);

INCLUDE_RODATA("fe/fememcard", D_004677D0);

INCLUDE_RODATA("fe/fememcard", D_004677E8);

INCLUDE_RODATA("fe/fememcard", D_00467800);

INCLUDE_RODATA("fe/fememcard", D_00467818);

INCLUDE_RODATA("fe/fememcard", D_00467830);

INCLUDE_RODATA("fe/fememcard", D_00467848);

INCLUDE_RODATA("fe/fememcard", D_00467860);

INCLUDE_RODATA("fe/fememcard", D_00467878);

INCLUDE_RODATA("fe/fememcard", D_00467898);

INCLUDE_RODATA("fe/fememcard", D_004678B0);

INCLUDE_RODATA("fe/fememcard", D_004678C8);

INCLUDE_ASM("fe/fememcard", func_001D8700);

INCLUDE_ASM("fe/fememcard", func_001D8BE0);

INCLUDE_ASM("fe/fememcard", exitSave__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::exitSave()
{
    mIsSavePressed = false;
    mIsProcessing = false;
    mState = 1;
}
#endif

INCLUDE_ASM("fe/fememcard", cFEMemCard_onInputBegin);

INCLUDE_ASM("fe/fememcard", func_001D8D68);

INCLUDE_RODATA("fe/fememcard", D_00467940);

INCLUDE_RODATA("fe/fememcard", D_00467950);

INCLUDE_ASM("fe/fememcard", func_001D8DE0);

INCLUDE_ASM("fe/fememcard", func_001D9258);

INCLUDE_ASM("fe/fememcard", SetLoadPressed__10cFEMemCardb);
#ifdef SKIP_ASM
void cFEMemCard::SetLoadPressed(bool pressed)
{
    mIsLoadPressed = pressed;
    if (pressed)
    {
        cMCOverlayManager* manager = D_004A28A8->getMCManager();
        manager->mpMemCard->GetTitleString(manager->mFileCursor, mTitleString);
    }
    else
    {
        mTitleString[0] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", func_001D9368);

INCLUDE_ASM("fe/fememcard", func_001D93A8__Fv);
#ifdef SKIP_ASM
void func_001D93A8() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D93B0);

INCLUDE_ASM("fe/fememcard", func_001D93C0__Fv);
#ifdef SKIP_ASM
void func_001D93C0() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D93C8__Fv);
#ifdef SKIP_ASM
void func_001D93C8() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D93D0__Fv);
#ifdef SKIP_ASM
void func_001D93D0() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D93D8);

INCLUDE_ASM("fe/fememcard", func_001D93E8);

INCLUDE_ASM("fe/fememcard", cFEMemCard_triggerDisplayState);

INCLUDE_ASM("fe/fememcard", checkNextAvailableDevice__10cFEMemCardP17cMCOverlayManagerib);
#ifdef SKIP_ASM
// 68.07%: retail builds the step with movn and sets the return value in the branch delay slots; see
// docs/problematic_functions.md.
// 1 if there is a device after (or before, when previous is set) the given one, -1 if not.
int cFEMemCard::checkNextAvailableDevice(cMCOverlayManager* manager, int device, bool previous)
{
    int step = previous ? -1 : 1;
    device += step;
    if (device < 0 || device > manager->mMaxDevices - 1)
    {
        return -1;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fememcard", func_001D9818);

INCLUDE_ASM("fe/fememcard", func_001D9878__Fv);
#ifdef SKIP_ASM
void func_001D9878() {}
#endif

INCLUDE_ASM("fe/fememcard", func_001D9880);

INCLUDE_ASM("fe/fememcard", cFEMemCard_createReadBuffer);

INCLUDE_RODATA("fe/fememcard", D_00467980);

INCLUDE_RODATA("fe/fememcard", D_00467990);

INCLUDE_ASM("fe/fememcard", __15cFEPopupConfirmP9cUIEngineP8cUIStatePUsbT4iT4T4);

INCLUDE_ASM("fe/fememcard", func_001D9A80);

