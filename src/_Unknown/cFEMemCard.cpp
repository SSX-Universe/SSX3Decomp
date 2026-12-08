#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/cFEMemCard", isSavePressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isSavePressed()
{
    return mInstance->mIsSavePressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isLoadPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isLoadPressed()
{
    return mInstance->mIsLoadPressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isDeletePressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isDeletePressed()
{
    return mInstance->mIsDeletePressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isCancelPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isCancelPressed()
{
    bool pressed = mInstance->mIsCancelPressed;
    mInstance->mIsCancelPressed = false;
    return pressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isOWPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isOWPressed()
{
    return mInstance->mIsOverwriteOK;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isDeviceSelected__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isDeviceSelected()
{
    return mInstance->mIsProcessing;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isNextMCPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isNextMCPressed()
{
    bool pressed = mInstance->mDoNextMemCard;
    mInstance->mDoNextMemCard = false;
    return pressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isPrevMCPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isPrevMCPressed()
{
    bool pressed = mInstance->mDoPrevMemCard;
    mInstance->mDoPrevMemCard = false;
    return pressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", isFormatPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isFormatPressed()
{
    return mInstance->mIsFormatPressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", callbackIsRetryPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::callbackIsRetryPressed()
{
    bool pressed = mInstance->mIsRetryPressed;
    mInstance->mIsRetryPressed = false;
    return pressed;
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", func_001DDDC8);

INCLUDE_ASM("_Unknown/cFEMemCard", onCreateScreen__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::onCreateScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", onMenuGainFocus__10cFEMemCardP8cUIGroup);
#ifdef SKIP_ASM
void cFEMemCard::onMenuGainFocus(cUIGroup* group)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", onWidgetEvent__10cFEMemCardP8cUIThingUi);
#ifdef SKIP_ASM
void cFEMemCard::onWidgetEvent(cUIThing* thing, unsigned int event)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", displayStatus__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::displayStatus()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", updateDone__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateDone()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", hideActionButtons__10cFEMemCardb);
#ifdef SKIP_ASM
void cFEMemCard::hideActionButtons(bool hide)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", hideDeleteButton__10cFEMemCardb);
#ifdef SKIP_ASM
void cFEMemCard::hideDeleteButton(bool hide)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEMemCard", hideMainButton__10cFEMemCardbT1);
#ifdef SKIP_ASM
void cFEMemCard::hideMainButton(bool hide, bool other)
{
}
#endif
