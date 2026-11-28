#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

#include "common.h"
#include "sound/soundsys.h"

struct t4Vector;
class cController;
class cBankMonitorInstance;

// Called for each monitored sound bank instance.
typedef void (cController::*tSndPlayCallback)(cBankMonitorInstance*, float);

// The sound library's per-voice play options (names from the PSP debug info). Size 0x18.
struct SNDPLAYOPTS {
    /* 0x00 */ signed char vol;
    /* 0x01 */ signed char bend;
    /* 0x02 */ signed char keynum;
    /* 0x03 */ signed char velocity;
    /* 0x04 */ signed char drylevel;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ char pad[2];
    /* 0x08 */ unsigned short azimuth;
    /* 0x0A */ short elevation;
    /* 0x0C */ unsigned short pitchmult;
    /* 0x0E */ unsigned short timemult;
    /* 0x10 */ unsigned short tempomult;
    /* 0x12 */ unsigned short pad2;
    /* 0x14 */ unsigned short lowpasscutoff;
    /* 0x16 */ unsigned short highpasscutoff;
};

extern "C" void SNDplaysetdef(SNDPLAYOPTS* opts);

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
    cSndPlayOpts(eSOUNDDEF_MODE mode);
    ~cSndPlayOpts();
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
    void OPTS_ScaleVol(float scale);
    void OPTS_ScaleVol(int scale);
    void OPTS_Bend(signed char bend);
    void OPTS_PitchMult(unsigned short mult);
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
    void OPTS_Ptr(void* ptr);
    void OPTS_VolControl(float* control);
    void OPTS_Callback(tSndPlayCallback callback);
    void OPTS_ExternalVol(bool external);
    void OPTS_MapToMaxVol(int vol);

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

#endif /* SOUND_SNDPLAYOPTS_H */
