#include "common.h"
#include "render/bxshadow.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_00375990", LockShadowTexture__13cPlayerShadow);
#ifdef SKIP_ASM
// Gets the texture the shadow is rendered into, the first time it is needed.
void cPlayerShadow::LockShadowTexture()
{
    if (mLockTexture < 0) {
        mLockTexture = D_004A5B80->AddLockedFrameTexture(mShadowTexWidth, mShadowTexHeight, 2);
    }
}
#endif
