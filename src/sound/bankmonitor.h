#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

#pragma interface

#include "common.h"
#include "snd.h"

#include "sound/monitor.h"
#include "sound/sndplayopts.h"
#include "vector.h"

class cBankMonitor;
class cStreamInstance;

// What a monitored instance plays (PSP names).
enum eMonitorType {
    MONITOR_NONE = 0,
    MONITOR_BANK = 1,
    MONITOR_MIDI = 2,
    MONITOR_STREAM = 3,
};

// One sound a bank monitor is tracking. Names from the PSP build; the PS2 bools are 4 bytes, so the
// members from mTwoPlayerPan on are 4 bytes further on. Size 0xC0; only the members used by decompiled
// code are declared.
class cBankMonitorInstance {
public:
    cBankMonitorInstance();
    ~cBankMonitorInstance();
    void StopSound();
    void RestartSound(cBankMonitor* monitor);
    bool CheckActive(cBankMonitor* monitor, float dist);
    void SetBank(int Bank, int Patch);
    void SetStream(int bank, const char* name, int unknown);
    void SetMIDI(int bank, int patch);
    float DistSq(const t4Vector& a, const t4Vector& b);
    void Reset();
    // Whether callback is the one this instance calls.
    bool Calls(tSndPlayCallback callback) { return callback == mCallback; }
    bool DonePlaying();
    bool IsFree();
    void PitchUpdate(int Pitch);
    void* GetPtr() const { return mPtr; }     // PSP name (out of line there)
    void UpdateVol(int vol) { mBaseVol = vol; } // PSP name (out of line there)
    void VolUpdate(int Vol);
    void Pause();
    void Resume();
    int Dist2Vol(int Vol, float Dist, float Vanish);
    float Doppler(float delta, float time);
    void PosUpdate(int azimuth, int elevation);
    void SetLastDistance(cBankMonitor* monitor);
    void InvalidateDoppler() { mLastDist = -1.0f; }
    // The setters below are PSP inlines.
    void SetType(eMonitorType type) { mMonitorType = type; }
    void SetHandle(int handle) { mHandle = handle; }
    void SetVolControl(float* control) { mVolControl = control; }
    void SetBaseVol(int vol) { mBaseVol = vol; }
    void SetPosition(const t4Vector* position) { mPosition = position; }
    void SetCallback(tSndPlayCallback callback) { mCallback = callback; }
    void SetPtr(void* ptr) { mPtr = ptr; }
    void SetViewport(int viewport) { mViewport = viewport; }
    void SetVanish(float vanish) { mVanish = vanish; }
    void SetRadius(float radius) { mRadius = radius; }
    void SetVolMultiplier(float multiplier) { mVolMultiplier = multiplier; }
    void SetExternalVol(bool external) { mExternalVol = external; }
    void SetMapToMaxVol(int vol) { mMapToMaxVol = vol; }
    void SetTwoPlayerPan(bool pan) { mTwoPlayerPan = pan; }
    void SetTwoPlayerSide(int side) { mTwoPlayerSide = side; }
    void SetActive(bool active) { mActive = active; }
    // Keeps a copy of the position, for a sound that stays where it started.
    void SetStatic()
    {
        mConstPos = *mPosition;
        mPosition = &mConstPos;
    }
    void SetCloseOnEnd(bool closeOnEnd)
    {
        if (!mCloseStateLocked) {
            mCloseOnEnd = closeOnEnd;
        }
    }
    void Fade(float time, int volume, bool stopAtEnd);
    void Update3D(cBankMonitor* monitor, float delta);
    void Update(cController* controller, float delta);

    /* 0x00 */ int mMonitorType; // eMonitorType
    /* 0x04 */ int mHandle;
    /* 0x08 */ bool mActive;
    // mRestartInfo in the PSP build, a union by monitor type; only a bank monitor's two words are declared.
    union {
        /* 0x0C */ int mRestartBank;
        /* 0x0C */ cStreamInstance* mStream; // a stream monitor's
    };
    union {
        /* 0x10 */ int mRestartPatch;
        /* 0x10 */ char mRestartName[0x40]; // a stream's file name, by SetStream
    };
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int mFading;
    /* 0x58 */ bool mCloseStateLocked;
    /* 0x5C */ float mLastDist;
    /* 0x60 */ float* mVolControl;
    /* 0x64 */ int mBaseVol;
    /* 0x68 */ const t4Vector* mPosition;
    /* 0x6C */ char Unknown6C[0x4];
    /* 0x70 */ t4Vector mConstPos;
    /* 0x80 */ void* mPtr;
    /* 0x84 */ int mViewport;
    /* 0x88 */ float mVanish;
    /* 0x8C */ float mRadius;
    /* 0x90 */ float mVolMultiplier;
    /* 0x94 */ bool mExternalVol;
    /* 0x98 */ int mMapToMaxVol;
    /* 0x9C */ bool mCloseOnEnd;
    /* 0xA0 */ bool mTwoPlayerPan;
    /* 0xA4 */ int mTwoPlayerSide;
    /* 0xA8 */ tSndPlayCallback mCallback;
    /* 0xB0 */ int mLastPitch;
    /* 0xB4 */ int mLastVolume;
    /* 0xB8 */ int mLastAzimuth;
    /* 0xBC */ char UnknownBC[0x4];
};

// Monitors the sounds played from banks. 0x8F0 bytes before its virtual cSoundSys base (PSP 0x8EC: the
// bools are 4 bytes here).
class cBankMonitor : public cMonitor {
public:
    cBankMonitor(eSOUNDDEF_MODE mode);
    ~cBankMonitor();

    // Vtable slots 2-6 (0x483B48; slot 1 is cMonitor::MONITOR_Update). Slots 5 and 6 are pure in retail:
    // cSSXAudio's base at 0x0 (PSP cController) overrides BANKMONITOR_Update, cSSXAudio the DestroyAll pair and Calc3DPos. Calc3DPos positions an
    // instance's sound in opts and returns the squared distance to it.
    virtual void BANKMONITOR_DestroyAll();
    virtual void BANKMONITOR_DestroyAll(tSndPlayCallback callback); // destroys the instances that call callback
    virtual void BANKMONITOR_DestroyAllWithPtr(void* ptr);           // cSSXAudio::StopRiderSound passes the rider
    virtual void BANKMONITOR_Update(float dt) = 0;
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts) = 0;

    void BANKMONITOR_Pause();
    void BANKMONITOR_Resume();
    void BANKMONITOR_CameraChange(); // clears the instances' last distances
    void BANKMONITOR_StopHandle(int handle, float fadeTime, eMonitorType type);
    int FindFreeInstance(int which);
    void BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type);
    void BANKMONITOR_Destroy(int index);
    void BANKMONITOR_StopBank(int bank, float fadeTime);
    int BANKMONITOR_Active();
    int BANKMONITOR_Used();
    void func_002ADDA0(); // unnamed (_Unknown/func_002ADDA0)
    cBankMonitorInstance* BANKMONITOR_GetHandle(int handle, eMonitorType type);
    // Takes a free instance for a sound the library has just started, set up from the current play options.
    cBankMonitorInstance* BANKMONITOR_Create(int handle, int vol, eMonitorType type);
    // PSP names; inline (out-of-line copies follow the cMonitor ones).
    cBankMonitorInstance* BANKMONITOR_GetInstance(int index) { return &mBankMonitorInstance[index]; }
    int BANKMONITOR_Paused() { return mPaused; }
    void BANKMONITOR_SetDoppler(bool enable) { mDopplerEnable = enable; }
    void BANKMONITOR_SetPositional(bool enable) { mPositionalEnable = enable; }
    bool BANKMONITOR_DopplerEnabled() { return mDopplerEnable; }
    bool BANKMONITOR_PositionalEnabled() { return mPositionalEnable; }

    /* 0x8DC */ volatile int mReEntry;
    /* 0x8E0 */ bool mDopplerEnable;
    /* 0x8E4 */ bool mPositionalEnable;
    /* 0x8E8 */ int mPaused;
    /* 0x8EC */ cBankMonitorInstance* mBankMonitorInstance;
};

#endif /* SOUND_BANKMONITOR_H */
