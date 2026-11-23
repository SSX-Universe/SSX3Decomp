#include "common.h"
#include "sound/sndplayopts.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))

INCLUDE_ASM("sound/sndplayopts", OPTS_Current__12cSndPlayOpts);
#ifdef SKIP_ASM
SNDPLAYOPTS* cSndPlayOpts::OPTS_Current()
{
    return &mCurrent[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPos__12cSndPlayOpts);
#ifdef SKIP_ASM
const t4Vector* cSndPlayOpts::OPTS_GetPos()
{
    return mPosition[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetStaticPos__12cSndPlayOpts);
#ifdef SKIP_ASM
bool cSndPlayOpts::OPTS_GetStaticPos()
{
    return mPosStatic[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVol__12cSndPlayOpts);
#ifdef SKIP_ASM
int cSndPlayOpts::OPTS_GetVol()
{
    return mBaseVol[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVolControl__12cSndPlayOpts);
#ifdef SKIP_ASM
float* cSndPlayOpts::OPTS_GetVolControl()
{
    return mVolControl[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetCallback__12cSndPlayOpts);
#ifdef SKIP_ASM
tSndPlayCallback cSndPlayOpts::OPTS_GetCallback()
{
    return mCallback[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetAzimuth__12cSndPlayOpts);
#ifdef SKIP_ASM
unsigned short cSndPlayOpts::OPTS_GetAzimuth()
{
    return mCurrent[mInst].azimuth;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetElevation__12cSndPlayOpts);
#ifdef SKIP_ASM
short cSndPlayOpts::OPTS_GetElevation()
{
    return mCurrent[mInst].elevation;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetDelay__12cSndPlayOpts);
#ifdef SKIP_ASM
cDelayOpts* cSndPlayOpts::OPTS_GetDelay()
{
    return &mDelay[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPtr__12cSndPlayOpts);
#ifdef SKIP_ASM
void* cSndPlayOpts::OPTS_GetPtr()
{
    return mPtr[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetViewport__12cSndPlayOpts);
#ifdef SKIP_ASM
int cSndPlayOpts::OPTS_GetViewport()
{
    return mViewport[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVanish__12cSndPlayOpts);
#ifdef SKIP_ASM
float cSndPlayOpts::OPTS_GetVanish()
{
    return mVanish[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetRadius__12cSndPlayOpts);
#ifdef SKIP_ASM
float cSndPlayOpts::OPTS_GetRadius()
{
    return mRadius[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetExternalVol__12cSndPlayOpts);
#ifdef SKIP_ASM
bool cSndPlayOpts::OPTS_GetExternalVol()
{
    return mExternalVol[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetMapToMaxVol__12cSndPlayOpts);
#ifdef SKIP_ASM
int cSndPlayOpts::OPTS_GetMapToMaxVol()
{
    return mMapToMaxVol[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetCloseOnEnd__12cSndPlayOpts);
#ifdef SKIP_ASM
bool cSndPlayOpts::OPTS_GetCloseOnEnd()
{
    return mCloseOnEnd[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetTwoPlayerPan__12cSndPlayOpts);
#ifdef SKIP_ASM
bool cSndPlayOpts::OPTS_GetTwoPlayerPan()
{
    return mTwoPlayerPan[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_GetTwoPlayerSide__12cSndPlayOpts);
#ifdef SKIP_ASM
int cSndPlayOpts::OPTS_GetTwoPlayerSide()
{
    return mTwoPlayerSide[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_LibDefault__12cSndPlayOpts);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_LibDefault()
{
    SNDplaysetdef(&mCurrent[mInst]);
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_SetDefault__12cSndPlayOpts);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_SetDefault()
{
    mDefault = mCurrent[mInst];
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Reset__12cSndPlayOpts);
#ifdef SKIP_ASM
// Shared by OPTS_Reset and OPTS_Open: the PS2 build has the reset inlined into OPTS_Open, and an inline
// function is only emitted out of line at the end of the file, so the body is a separate inline here.
inline void cSndPlayOpts::resetCurrent()
{
    mCurrent[mInst] = mDefault;
    mPosition[mInst] = 0;
    mPosStatic[mInst] = false;
    mBaseVol[mInst] = mCurrent[mInst].vol;
    mVolControl[mInst] = 0;
    mCallback[mInst] = 0;
    mPtr[mInst] = 0;
    mViewport[mInst] = 0;
    mVanish[mInst] = 0.0f;
    mRadius[mInst] = 0.0f;
    mDelay[mInst].mCount = 0;
    mDelay[mInst].mTime = 100;
    mDelay[mInst].mFeedback = 90;
    mDelay[mInst].mLevel = 50;
    mExternalVol[mInst] = false;
    mTwoPlayerPan[mInst] = false;
    mTwoPlayerSide[mInst] = 0;
    mMapToMaxVol[mInst] = 127;
    mCloseOnEnd[mInst] = true;
}

void cSndPlayOpts::OPTS_Reset()
{
    resetCurrent();
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Open__12cSndPlayOpts);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Open()
{
    mInst++;
    resetCurrent();
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Close__12cSndPlayOpts);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Close()
{
    mInst--;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Key__12cSndPlayOptsSc);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Key(signed char key)
{
    mCurrent[mInst].keynum = key;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Velocity__12cSndPlayOptsSc);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Velocity(signed char velocity)
{
    mCurrent[mInst].velocity = velocity;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Vol__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Vol(int vol)
{
    mBaseVol[mInst] = vol;
    mCurrent[mInst].vol = MAX(MIN(mBaseVol[mInst], 127), 0);
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsf);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_ScaleVol(float scale)
{
    mBaseVol[mInst] = MAX(MIN(mBaseVol[mInst] * scale, 127.0f), 0.0f);
    mCurrent[mInst].vol = MAX(MIN(mBaseVol[mInst], 127), 0);
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_ScaleVol(int scale)
{
    mBaseVol[mInst] = MAX(MIN(mBaseVol[mInst] * scale / 127, 127), 0);
    mCurrent[mInst].vol = MAX(MIN(mBaseVol[mInst], 127), 0);
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Bend__12cSndPlayOptsSc);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Bend(signed char bend)
{
    mCurrent[mInst].bend = bend;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_PitchMult__12cSndPlayOptsUs);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_PitchMult(unsigned short mult)
{
    mCurrent[mInst].pitchmult = mult;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayCount__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_DelayCount(int count)
{
    mDelay[mInst].mCount = count;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayTime__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_DelayTime(int time)
{
    mDelay[mInst].mTime = time;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayFeedback__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_DelayFeedback(int feedback)
{
    mDelay[mInst].mFeedback = feedback;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayLevel__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_DelayLevel(int level)
{
    mDelay[mInst].mLevel = level;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Azimuth__12cSndPlayOptsUs);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Azimuth(unsigned short azimuth)
{
    mCurrent[mInst].azimuth = azimuth;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Elevation__12cSndPlayOptss);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Elevation(short elevation)
{
    mCurrent[mInst].elevation = elevation;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Position__12cSndPlayOptsPC8t4Vector);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Position(const t4Vector* pos)
{
    mPosition[mInst] = pos;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_StaticPos__12cSndPlayOpts);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_StaticPos()
{
    mPosStatic[mInst] = true;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Viewport__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Viewport(int viewport)
{
    mViewport[mInst] = viewport;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_LowPassCutOffFrequency__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_LowPassCutOffFrequency(int frequency)
{
    mCurrent[mInst].lowpasscutoff = MAX(MIN(frequency, 0xFFFF), 0);
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Ptr__12cSndPlayOptsPv);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Ptr(void* ptr)
{
    mPtr[mInst] = ptr;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_VolControl__12cSndPlayOptsPf);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_VolControl(float* control)
{
    mVolControl[mInst] = control;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_Callback__12cSndPlayOptsPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Callback(tSndPlayCallback callback)
{
    mCallback[mInst] = callback;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_ExternalVol__12cSndPlayOptsb);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_ExternalVol(bool external)
{
    mExternalVol[mInst] = external;
}
#endif

INCLUDE_ASM("sound/sndplayopts", OPTS_MapToMaxVol__12cSndPlayOptsi);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_MapToMaxVol(int vol)
{
    mMapToMaxVol[mInst] = vol;
}
#endif

