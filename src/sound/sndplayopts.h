#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

#pragma interface

#include "common.h"
#include "snd.h"
#include "sound/soundsys.h"

struct t4Vector;
class cController;
class cBankMonitorInstance;

// Called for each monitored sound bank instance.
typedef void (cController::*tSndPlayCallback)(cBankMonitorInstance*, float);

// Size 0x10.
struct cDelayOpts {
    /* 0x0 */ int mTime;
    /* 0x4 */ int mCount;
    /* 0x8 */ int mFeedback;
    /* 0xC */ int mLevel;
};

// A stack of play options: OPTS_Open pushes a level, the setters change the current level (mInst) and
// OPTS_Close pops it. Same layout as the PSP build: 0x88 bytes before its virtual cSoundSys base. Only the
// members used by decompiled code are declared.
class cSndPlayOpts : virtual public cSoundSys {
public:
    cSndPlayOpts(eSOUNDDEF_MODE audioMode);
    ~cSndPlayOpts();
    int OPTS_Instance();
    SNDPLAYOPTS* OPTS_Current();
    const t4Vector* OPTS_GetPos();
    bool OPTS_GetStaticPos();
    int OPTS_GetVol();
    float* OPTS_GetVolControl();
    tSndPlayCallback OPTS_GetCallback();
    unsigned short OPTS_GetAzimuth();
    short OPTS_GetElevation();
    cDelayOpts* OPTS_GetDelay();
    void* OPTS_GetPtr();
    int OPTS_GetViewport();
    float OPTS_GetVanish();
    float OPTS_GetRadius();
    bool OPTS_GetExternalVol();
    int OPTS_GetMapToMaxVol();
    bool OPTS_GetCloseOnEnd();
    bool OPTS_GetTwoPlayerPan();
    int OPTS_GetTwoPlayerSide();
    void OPTS_LibDefault();
    void OPTS_SetDefault();
    void OPTS_Reset();
    void resetCurrent();
    void OPTS_Open();
    void OPTS_Close();
    void OPTS_Key(signed char key);
    void OPTS_Velocity(signed char velocity);
    void OPTS_Vol(int vol);
    void OPTS_ScaleVol(float Scale);
    void OPTS_ScaleVol(int scale);
    void OPTS_Bend(signed char bend);
    void OPTS_PitchMult(unsigned short PitchMult);
    void OPTS_DelayCount(int count);
    void OPTS_DelayTime(int time);
    void OPTS_DelayFeedback(int feedback);
    void OPTS_DelayLevel(int level);
    void OPTS_Azimuth(unsigned short azimuth);
    void OPTS_Elevation(short elevation);
    void OPTS_Position(const t4Vector* pos);
    void OPTS_StaticPos();
    void OPTS_Viewport(int viewport);
    void OPTS_LowPassCutOffFrequency(int frequency);
    void OPTS_Ptr(void* Ptr);
    void OPTS_VolControl(float* control);
    void OPTS_Callback(tSndPlayCallback Callback);
    void OPTS_ExternalVol(bool value);
    void OPTS_MapToMaxVol(int value);
    void OPTS_CloseOnEnd(bool value);
    void OPTS_TwoPlayerPan(bool value);
    void OPTS_TwoPlayerSide(int value);
    // Sets mRadius, and mVanish to vanish, or to radius when vanish is negative (unnamed; sound/sndplayopts).
    void OPTS_Radius(float Dist, float Vanish);

    // virtual base pointer (cSoundSys) at 0x0
    /* 0x04 */ SNDPLAYOPTS mDefault;
    /* 0x1C */ volatile int mInst;
    /* 0x20 */ SNDPLAYOPTS* mCurrent;
    /* 0x24 */ const t4Vector* mPosition[4];
    /* 0x34 */ bool* mPosStatic;
    /* 0x38 */ int* mBaseVol;
    /* 0x3C */ float** mVolControl;
    /* 0x40 */ tSndPlayCallback mCallback[4];
    /* 0x60 */ void** mPtr;
    /* 0x64 */ int* mViewport;
    /* 0x68 */ float* mVanish;
    /* 0x6C */ float* mRadius;
    /* 0x70 */ cDelayOpts* mDelay;
    /* 0x74 */ bool* mExternalVol;
    /* 0x78 */ int* mMapToMaxVol;
    /* 0x7C */ bool* mCloseOnEnd;
    /* 0x80 */ bool* mTwoPlayerPan;
    /* 0x84 */ int* mTwoPlayerSide;
};

// Inline, as in the July 17 prototype (a .gnu.linkonce section for every OPTS_ method); retail never
// calls one out of line. sound/sndplayopts emits the out-of-line copies.
#define SNDOPTS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SNDOPTS_MAX(a, b) ((a) >= (b) ? (a) : (b))

inline int cSndPlayOpts::OPTS_Instance()
{
    return mInst;
}

inline SNDPLAYOPTS* cSndPlayOpts::OPTS_Current()
{
    return &mCurrent[mInst];
}

inline const t4Vector* cSndPlayOpts::OPTS_GetPos()
{
    return mPosition[mInst];
}

inline bool cSndPlayOpts::OPTS_GetStaticPos()
{
    return mPosStatic[mInst];
}

inline int cSndPlayOpts::OPTS_GetVol()
{
    return mBaseVol[mInst];
}

inline float* cSndPlayOpts::OPTS_GetVolControl()
{
    return mVolControl[mInst];
}

inline tSndPlayCallback cSndPlayOpts::OPTS_GetCallback()
{
    return mCallback[mInst];
}

inline unsigned short cSndPlayOpts::OPTS_GetAzimuth()
{
    return mCurrent[mInst].azimuth;
}

inline short cSndPlayOpts::OPTS_GetElevation()
{
    return mCurrent[mInst].elevation;
}

inline cDelayOpts* cSndPlayOpts::OPTS_GetDelay()
{
    return &mDelay[mInst];
}

inline void* cSndPlayOpts::OPTS_GetPtr()
{
    return mPtr[mInst];
}

inline int cSndPlayOpts::OPTS_GetViewport()
{
    return mViewport[mInst];
}

inline float cSndPlayOpts::OPTS_GetVanish()
{
    return mVanish[mInst];
}

inline float cSndPlayOpts::OPTS_GetRadius()
{
    return mRadius[mInst];
}

inline bool cSndPlayOpts::OPTS_GetExternalVol()
{
    return mExternalVol[mInst];
}

inline int cSndPlayOpts::OPTS_GetMapToMaxVol()
{
    return mMapToMaxVol[mInst];
}

inline bool cSndPlayOpts::OPTS_GetCloseOnEnd()
{
    return mCloseOnEnd[mInst];
}

inline bool cSndPlayOpts::OPTS_GetTwoPlayerPan()
{
    return mTwoPlayerPan[mInst];
}

inline int cSndPlayOpts::OPTS_GetTwoPlayerSide()
{
    return mTwoPlayerSide[mInst];
}

inline void cSndPlayOpts::OPTS_LibDefault()
{
    SNDplaysetdef(&mCurrent[mInst]);
}

inline void cSndPlayOpts::OPTS_SetDefault()
{
    mDefault = mCurrent[mInst];
}

// Shared by OPTS_Reset and OPTS_Open.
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

inline void cSndPlayOpts::OPTS_Reset()
{
    resetCurrent();
}

inline void cSndPlayOpts::OPTS_Open()
{
    mInst++;
    resetCurrent();
}

inline void cSndPlayOpts::OPTS_Close()
{
    mInst--;
}

inline void cSndPlayOpts::OPTS_Key(signed char key)
{
    mCurrent[mInst].keynum = key;
}

inline void cSndPlayOpts::OPTS_Velocity(signed char velocity)
{
    mCurrent[mInst].velocity = velocity;
}

inline void cSndPlayOpts::OPTS_Vol(int vol)
{
    mBaseVol[mInst] = vol;
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_ScaleVol(float Scale)
{
    mBaseVol[mInst] = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst] * Scale, 127.0f), 0.0f);
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_ScaleVol(int scale)
{
    mBaseVol[mInst] = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst] * scale / 127, 127), 0);
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_Bend(signed char bend)
{
    mCurrent[mInst].bend = bend;
}

inline void cSndPlayOpts::OPTS_PitchMult(unsigned short PitchMult)
{
    mCurrent[mInst].pitchmult = PitchMult;
}

inline void cSndPlayOpts::OPTS_DelayCount(int count)
{
    mDelay[mInst].mCount = count;
}

inline void cSndPlayOpts::OPTS_DelayTime(int time)
{
    mDelay[mInst].mTime = time;
}

inline void cSndPlayOpts::OPTS_DelayFeedback(int feedback)
{
    mDelay[mInst].mFeedback = feedback;
}

inline void cSndPlayOpts::OPTS_DelayLevel(int level)
{
    mDelay[mInst].mLevel = level;
}

inline void cSndPlayOpts::OPTS_Azimuth(unsigned short azimuth)
{
    mCurrent[mInst].azimuth = azimuth;
}

inline void cSndPlayOpts::OPTS_Elevation(short elevation)
{
    mCurrent[mInst].elevation = elevation;
}

inline void cSndPlayOpts::OPTS_Position(const t4Vector* pos)
{
    mPosition[mInst] = pos;
}

inline void cSndPlayOpts::OPTS_StaticPos()
{
    mPosStatic[mInst] = true;
}

inline void cSndPlayOpts::OPTS_Viewport(int viewport)
{
    mViewport[mInst] = viewport;
}

inline void cSndPlayOpts::OPTS_LowPassCutOffFrequency(int frequency)
{
    mCurrent[mInst].lowpasscutoff = SNDOPTS_MAX(SNDOPTS_MIN(frequency, 0xFFFF), 0);
}

inline void cSndPlayOpts::OPTS_Ptr(void* Ptr)
{
    mPtr[mInst] = Ptr;
}

inline void cSndPlayOpts::OPTS_VolControl(float* control)
{
    mVolControl[mInst] = control;
}

inline void cSndPlayOpts::OPTS_Callback(tSndPlayCallback Callback)
{
    mCallback[mInst] = Callback;
}

inline void cSndPlayOpts::OPTS_ExternalVol(bool value)
{
    mExternalVol[mInst] = value;
}

inline void cSndPlayOpts::OPTS_MapToMaxVol(int value)
{
    mMapToMaxVol[mInst] = value;
}

inline void cSndPlayOpts::OPTS_CloseOnEnd(bool value)
{
    mCloseOnEnd[mInst] = value;
}

inline void cSndPlayOpts::OPTS_TwoPlayerPan(bool value)
{
    mTwoPlayerPan[mInst] = value;
}

inline void cSndPlayOpts::OPTS_TwoPlayerSide(int value)
{
    mTwoPlayerSide[mInst] = value;
}

#endif /* SOUND_SNDPLAYOPTS_H */
