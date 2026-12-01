#include "common.h"
#include "visualfx/speedboostfx.h"
#include "bx/memman.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("visualfx/speedboostfx", __13cSpeedBoostFXi);
#ifdef SKIP_ASM
cSpeedBoostFX::cSpeedBoostFX()
{
    mStreamBuf = new ("cSpeedBoostStreamerFX", 0, 0) tSpeedBoostStreamerSeg[20];
    reset();
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", _$_13cSpeedBoostFX);
#ifdef SKIP_ASM
cSpeedBoostFX::~cSpeedBoostFX()
{
    if (mStreamBuf) {
        delete[] mStreamBuf;
    }
    static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->SetScreenBrightness(0.0f);
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", reset__13cSpeedBoostFX);
#ifdef SKIP_ASM
void cSpeedBoostFX::reset()
{
    mAlpha = 0.0f;
    mWidth = 0.0f;
    mVOffset = 0.0f;
    mCurrentTexture = 0x39;
    mSpeedBoostTrailCurrentLength = 0.0f;
    mSpeedBoostTrailNumSegs = 0;
    mSpeedBoostTrailCurrentSeg = 0;
    mLastSide = t4Vector(1.0f, 0.0f, 0.0f, 1.0f);
    mStreamBufLen = 0;
    mStreamBufHead = 0;
    int maxSegments = 0x12;
    if (ViewIndex >= 0) {
        maxSegments = 0x14;
    }
    mMaxStreamerSegments = maxSegments;
    mWasInAir = false;
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", func_002E66B8__13cSpeedBoostFX);

INCLUDE_ASM("visualfx/speedboostfx", func_002E6C08);

INCLUDE_ASM("visualfx/speedboostfx", func_002E7A10__13cSpeedBoostFX);

