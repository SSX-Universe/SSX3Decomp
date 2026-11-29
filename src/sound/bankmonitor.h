#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

#include "common.h"

// A stream request's state (PSP layout). Size 0x10.
struct SNDREQUESTSTATUS {
    /* 0x0 */ int state;
    /* 0x4 */ int currenttime;
    /* 0x8 */ int timetoend;
    /* 0xC */ int timebuffered;
};

extern "C" {
int SNDover(int handle);
int SNDseqstatus(int handle);
int SNDSTRM_requeststatus(int handle, SNDREQUESTSTATUS* status);
void SNDseqpause(int handle);
void SNDseqresume(int handle);
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SND3dpos(int handle, int azimuth, int elevation);
void SNDMIDI_azimuth(int handle, int azimuth);
void SNDautovol(int handle, int fadeTime, int volume);
void SNDvol(int handle, int volume);
void SNDseqvol(int handle, int volume);
// Unnamed library functions (0x003B89E0, 0x003B9920): stop a bank sound or a MIDI sequence.
void func_003B89E0(int handle);
void func_003B9920(int handle);
void SNDseqautovol(int handle, int fadeTime, int volume);
void SNDpitchmult(int handle, int pitch);
void SNDMIDI_pitchmult(int handle, int pitch);
}
#include "sound/monitor.h"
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
    void Reset();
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
    /* 0x10 */ int mRestartPatch;
    /* 0x14 */ char Unknown14[0x40];
    /* 0x54 */ int mFading;
    /* 0x58 */ bool mCloseStateLocked;
    /* 0x5C */ float mLastDist;
    /* 0x60 */ char Unknown60[0x10];
    /* 0x70 */ t4Vector mConstPos;
    /* 0x80 */ char Unknown80[0xC];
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

    // Vtable slots 2-5 (0x483B48) aren't identified yet. Slot 6 positions an instance's sound in opts and
    // returns the squared distance to it (cSSXAudio overrides it).
    virtual void UnknownSlot2();
    virtual void UnknownSlot3();
    virtual void UnknownSlot4();
    virtual void UnknownSlot5();
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts);

    void BANKMONITOR_Pause();
    void BANKMONITOR_Resume();
    void BANKMONITOR_CameraChange(); // clears the instances' last distances
    void BANKMONITOR_StopHandle(int handle, float fadeTime, eMonitorType type);
    int FindFreeInstance(int which);
    cBankMonitorInstance* BANKMONITOR_GetHandle(int handle, eMonitorType type);

    /* 0x8DC */ volatile int mReEntry;
    /* 0x8E0 */ bool mDopplerEnable;
    /* 0x8E4 */ bool mPositionalEnable;
    /* 0x8E8 */ int mPaused;
    /* 0x8EC */ cBankMonitorInstance* mBankMonitorInstance;
};

#endif /* SOUND_BANKMONITOR_H */
