#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B0340", __Q24RCMP11AV_SUBTITLE);
#ifdef SKIP_ASM
// The default subtitle: at (32, 350), 600 by 50, white, centred both ways, with no string id or frame.
RCMP::AV_SUBTITLE::AV_SUBTITLE()
{
    mPosX = 0x20;
    mPosY = 0x15E;
    mWidth = 0x258;
    mHeight = 0x32;
    mStrID = 0xFFFFFFFF;
    mA = 0xFF;
    mR = 0xFF;
    mG = 0xFF;
    mJustifyX = JUST_CENTER;
    mFrameNumber = 0xFFFFFFFF;
    mB = 0xFF;
    mJustifyY = JUST_CENTER;
    mShapeIndex = 0;
    mTexturePtr = 0;
    mStringPtr = 0;
    mWrapStringPtr = 0;
}
#endif
