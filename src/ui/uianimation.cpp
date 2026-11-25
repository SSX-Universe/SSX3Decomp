#include "common.h"
#include "ui/uianimation.h"

INCLUDE_ASM("ui/uianimation", setData__16cUIAnimationBankPc);
#ifdef SKIP_ASM
void cUIAnimationBank::setData(char* pData)
{
    mpAnimationBlock = (tUIAnimationBlock*)pData;
}
#endif

INCLUDE_ASM("ui/uianimation", getAnimationByHashName__16cUIAnimationBankUi);

INCLUDE_ASM("ui/uianimation", evalAtFrameFloat__C19cUIAnimationChanneli);

INCLUDE_ASM("ui/uianimation", getAnimChanType__C19cUIAnimationChannel);
#ifdef SKIP_ASM
unsigned short cUIAnimationChannel::getAnimChanType() const
{
    if (mpAnimChan)
    {
        return mpAnimChan->mType;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uianimation", setAnimChanData__19cUIAnimationChannelP14tUIAnimChannel);
#ifdef SKIP_ASM
void cUIAnimationChannel::setAnimChanData(tUIAnimChannel* pAnimChan)
{
    mpAnimChan = pAnimChan;
}
#endif

INCLUDE_ASM("ui/uianimation", cUIAnimation_cUIAnimation);

INCLUDE_ASM("ui/uianimation", func_003973A8);

INCLUDE_ASM("ui/uianimation", func_00397440);

INCLUDE_ASM("ui/uianimation", func_00397458);

INCLUDE_ASM("ui/uianimation", start__12cUIAnimationUcUs);

INCLUDE_RODATA("ui/uianimation", D_00493D60);

INCLUDE_ASM("ui/uianimation", updateFrame__12cUIAnimationUc);

INCLUDE_ASM("ui/uianimation", updateThing__12cUIAnimationP8cUIThingUcUs);

