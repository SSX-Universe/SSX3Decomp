#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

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
    ~cBankMonitorInstance() {}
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
    void VolUpdate(int Vol);
    void Pause();
    void Resume();
    int Dist2Vol(int Vol, float Dist, float Vanish);
    static float Doppler(float delta, float time);
    void PosUpdate(int azimuth, int elevation);
    void SetLastDistance(cBankMonitor* monitor);
    void InvalidateDoppler() { mLastDist = -1.0f; }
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
    /* 0x60 */ char Unknown60[0x10];
    /* 0x70 */ t4Vector mConstPos;
    /* 0x80 */ void* mPtr;
    /* 0x84 */ char Unknown84[0x8];
    /* 0x8C */ float mRadius;
    /* 0x90 */ float mVolMultiplier;
    /* 0x94 */ char Unknown94[0x8];
    /* 0x9C */ bool mCloseOnEnd;
    /* 0xA0 */ char UnknownA0[0x8];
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

    // Vtable slots 2-5 (0x483B48) aren't identified yet. Slot 6 positions an instance's sound in opts and
    // returns the squared distance to it (cSSXAudio overrides it).
    virtual void UnknownSlot2();
    // Destroys the instances that call callback (from its one caller, cCrowdSys's func_002A7718).
    virtual void UnknownSlot3(tSndPlayCallback callback);
    virtual void UnknownSlot4();
    virtual void UnknownSlot5();
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts);

    void BANKMONITOR_Pause();
    void BANKMONITOR_Resume();
    void BANKMONITOR_CameraChange(); // clears the instances' last distances
    void BANKMONITOR_StopHandle(int handle, float fadeTime, eMonitorType type);
    int FindFreeInstance(int which);
    void BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type);
    void BANKMONITOR_Destroy(int index);
    void BANKMONITOR_DestroyAll();
    void BANKMONITOR_DestroyAll(tSndPlayCallback callback);
    void BANKMONITOR_DestroyAllWithPtr(void* ptr);
    void BANKMONITOR_StopBank(int bank, float fadeTime);
    int BANKMONITOR_Active();
    int BANKMONITOR_Used();
    void func_002ADDA0(); // unnamed (_Unknown/func_002ADDA0)
    cBankMonitorInstance* BANKMONITOR_GetHandle(int handle, eMonitorType type);

    /* 0x8DC */ volatile int mReEntry;
    /* 0x8E0 */ bool mDopplerEnable;
    /* 0x8E4 */ bool mPositionalEnable;
    /* 0x8E8 */ int mPaused;
    /* 0x8EC */ cBankMonitorInstance* mBankMonitorInstance;
};

#endif /* SOUND_BANKMONITOR_H */
