#include "common.h"
#include "sound/sndplayopts.h"
#include "bx/memman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3750[] = "mPtr";
char D_004A3758[] = "mVanish";
char D_004A3760[] = "mRadius";
char D_004A3768[] = "mDelay";
#endif

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOptsi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// Allocates the four levels of every option, then fills the default options from the sound library's defaults.
cSndPlayOpts::cSndPlayOpts(eSOUNDDEF_MODE audioMode) : cSoundSys(audioMode)
{
    mInst = -1;
    mCurrent = new ("mCurrent", 0, 0) SNDPLAYOPTS[4];
    mPosStatic = new ("mPosStatic", 0, 0) bool[4];
    mBaseVol = new ("mBaseVol", 0, 0) int[4];
    mVolControl = new ("mVolControl", 0, 0) float*[4];
    mPtr = new ("mPtr", 0, 0) void*[4];
    mViewport = new ("mViewport", 0, 0) int[4];
    mVanish = new ("mVanish", 0, 0) float[4];
    mRadius = new ("mRadius", 0, 0) float[4];
    mDelay = new ("mDelay", 0, 0) cDelayOpts[4];
    mExternalVol = new ("mExternalVol", 0, 0) bool[4];
    mMapToMaxVol = new ("mMapToMaxVol", 0, 0) int[4];
    mCloseOnEnd = new ("mCloseOnEnd", 0, 0) bool[4];
    mTwoPlayerPan = new ("mTwoPlayerPan", 0, 0) bool[4];
    mTwoPlayerSide = new ("mTwoPlayerSide", 0, 0) int[4];
    OPTS_Open();
    OPTS_LibDefault();
    OPTS_SetDefault();
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/sndplayopts", _$_12cSndPlayOpts);
#ifdef SKIP_ASM
cSndPlayOpts::~cSndPlayOpts()
{
    if (mCurrent) {
        delete[] mCurrent;
    }
    if (mPosStatic) {
        delete[] mPosStatic;
    }
    if (mBaseVol) {
        delete[] mBaseVol;
    }
    if (mVolControl) {
        delete[] mVolControl;
    }
    if (mPtr) {
        delete[] mPtr;
    }
    if (mViewport) {
        delete[] mViewport;
    }
    if (mVanish) {
        delete[] mVanish;
    }
    if (mRadius) {
        delete[] mRadius;
    }
    if (mDelay) {
        delete[] mDelay;
    }
    if (mExternalVol) {
        delete[] mExternalVol;
    }
    if (mMapToMaxVol) {
        delete[] mMapToMaxVol;
    }
    if (mCloseOnEnd) {
        delete[] mCloseOnEnd;
    }
    if (mTwoPlayerPan) {
        delete[] mTwoPlayerPan;
    }
    if (mTwoPlayerSide) {
        delete[] mTwoPlayerSide;
    }
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Radius__12cSndPlayOptsff);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Radius(float Dist, float Vanish)
{
    mRadius[mInst] = Dist;
    if (Vanish < 0.0f) {
        mVanish[mInst] = Dist;
    } else {
        mVanish[mInst] = Vanish;
    }
}
#endif

INCLUDE_RODATA("sound/sndplayopts", D_00483178);

INCLUDE_RODATA("sound/sndplayopts", D_00483188);

INCLUDE_RODATA("sound/sndplayopts", D_00483198);

INCLUDE_RODATA("sound/sndplayopts", D_004831A8);

INCLUDE_RODATA("sound/sndplayopts", D_004831B8);

INCLUDE_RODATA("sound/sndplayopts", D_004831C8);

INCLUDE_RODATA("sound/sndplayopts", D_004831D8);

INCLUDE_RODATA("sound/sndplayopts", D_004831E8);

INCLUDE_RODATA("sound/sndplayopts", D_004831F8);

INCLUDE_RODATA("sound/sndplayopts", D_00483208);

