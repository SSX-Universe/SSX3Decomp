#include "common.h"
#include <string.h>
#include "eamath.h"
#include "sound/bankmonitor.h"
#include "sound/streamsys.h"
#include "bx/memman.h"
#include "debug.h"

INCLUDE_ASM("sound/bankmonitor", __20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::cBankMonitorInstance()
{
    mMonitorType = MONITOR_NONE;
    mFading = 0;
    mCloseStateLocked = false;
    mVolMultiplier = -1.0f;
    mLastPitch = 0x8000;
    mLastVolume = -1;
    mLastAzimuth = -30000;
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::~cBankMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/bankmonitor", DonePlaying__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Whether the sound has finished, asked of the library that plays this kind of sound.
bool cBankMonitorInstance::DonePlaying()
{
    switch (mMonitorType) {
    case MONITOR_BANK: {
        SNDSYS_entercritical();
        bool over = SNDover(mHandle) != 0;
        SNDSYS_leavecritical();
        return over;
    }
    case MONITOR_MIDI: {
        SNDSYS_entercritical();
        int status = SNDseqstatus(mHandle);
        SNDSYS_leavecritical();
        return status == 2 || status < 0;
    }
    case MONITOR_STREAM: {
        SNDREQUESTSTATUS status;
        SNDSYS_entercritical();
        if (SNDSTRM_requeststatus(mHandle, &status) >= 0) {
            SNDSYS_leavecritical();
            return status.state == 3;
        }
        SNDSYS_leavecritical();
        return true;
    }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Reset__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Reset()
{
    StopSound();
    mLastPitch = 0x8000;
    mLastVolume = -1;
    mMonitorType = MONITOR_NONE;
    mFading = 0;
    mCloseStateLocked = false;
    mLastAzimuth = 0xFFFF;
}
#endif

INCLUDE_ASM("sound/bankmonitor", IsFree__20cBankMonitorInstance);
#ifdef SKIP_ASM
// A slot is free when it holds no sound, or when its sound closes itself on end and has finished.
bool cBankMonitorInstance::IsFree()
{
    if (mMonitorType == MONITOR_NONE) {
        return true;
    }
    if (mCloseOnEnd && DonePlaying()) {
        Reset();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", DistSq__20cBankMonitorInstanceRC8t4VectorT1);
#ifdef SKIP_ASM
float cBankMonitorInstance::DistSq(const t4Vector& a, const t4Vector& b)
{
    float x = a.Vector.X - b.Vector.X;
    float y = a.Vector.Y - b.Vector.Y;
    float z = a.Vector.Z - b.Vector.Z;
    return x * x + y * y + z * z;
}
#endif

INCLUDE_ASM("sound/bankmonitor", ExpScale__Fiff);
#ifdef SKIP_ASM
// Volume at a distance: a squared fall-off that reaches 0 at vanish.
int ExpScale(int Vol, float Dist, float Vanish)
{
    Dist -= 0.5f;
    if (Dist < 0.0f) {
        Dist = 0.0f;
    }
    int out = 0;
    if (Dist < Vanish && 0.0f < Vanish) {
        float scale = (Vanish - Dist) / Vanish;
        out = (int)(scale * scale * Vol);
    }
    return out;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Dist2Vol__20cBankMonitorInstanceiff);
#ifdef SKIP_ASM
int cBankMonitorInstance::Dist2Vol(int Vol, float Dist, float Vanish)
{
    return ExpScale(Vol, Dist, Vanish);
}
#endif

INCLUDE_ASM("sound/bankmonitor", Doppler__20cBankMonitorInstanceff);
#ifdef SKIP_ASM
// Pitch multiplier for a sound moving at delta / time, clamped to +-20 mph (894.08 cm/s).
float cBankMonitorInstance::Doppler(float Delta, float Time)
{
    float speed = Delta / Time;
    const float kMaxSpeed = 20.0f * 44.704f; // 20 mph in cm/s
    if (speed < -kMaxSpeed) {
        speed = -kMaxSpeed;
    } else if (kMaxSpeed < speed) {
        speed = kMaxSpeed;
    }
    return (speed + 8000.0f) * (1.0f / 8000.0f);
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetBank__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetBank(int Bank, int Patch)
{
    mRestartBank = Bank;
    mRestartPatch = Patch;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetStream__20cBankMonitorInstanceiPCci);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetStream(int bank, const char* name, int unknown)
{
    mRestartBank = bank;
    strcpy(mRestartName, name);
    Unknown50 = unknown;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetMIDI__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetMIDI(int bank, int patch)
{
    mRestartBank = bank;
    mRestartPatch = patch;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetLastDistance__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetLastDistance(cBankMonitor* Monitor)
{
    SNDPLAYOPTS opts;
    mLastDist = EA::Math::fSqrt(Monitor->Calc3DPos(this, &opts));
}
#endif

INCLUDE_ASM("sound/bankmonitor", PosUpdate__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
// Repositions the sound, skipping azimuth changes smaller than 512.
void cBankMonitorInstance::PosUpdate(int Azimuth, int Elevation)
{
    int delta = Azimuth - mLastAzimuth;
    if (delta > -512 && delta < 512) {
        return;
    }
    mLastAzimuth = Azimuth;
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        SND3dpos(mHandle, Azimuth, Elevation);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        SNDMIDI_azimuth(mHandle, Azimuth);
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        mStream->Set3DPosition(Azimuth, Elevation);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", PitchUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Sets the pitch, skipping changes smaller than 256.
void cBankMonitorInstance::PitchUpdate(int Pitch)
{
    Pitch = (Pitch <? 0x3FFF) >? 0;
    int delta = Pitch - mLastPitch;
    if (delta > -256 && delta < 256) {
        return;
    }
    mLastPitch = Pitch;
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        SNDpitchmult(mHandle, Pitch);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        SNDMIDI_pitchmult(mHandle, Pitch);
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        mStream->SetPitch(Pitch);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", VolUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Applies the monitor's volume multiplier and sends the new volume when it moved by more than 4. A volume
// of -1 stops the sound instead.
void cBankMonitorInstance::VolUpdate(int Vol)
{
    int Level = Vol;
    switch (mMonitorType) {
    case MONITOR_BANK: // bank
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        SNDSYS_entercritical();
        if (Level == -1) {
            SNDstop(mHandle);
        } else {
            SNDvol(mHandle, Vol);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI: // MIDI sequence
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        SNDSYS_entercritical();
        if (Level == -1) {
            SNDseqstop(mHandle);
        } else {
            SNDseqvol(mHandle, Vol);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM: // stream
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        if (Level == -1) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(Vol);
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", StopSound__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Starts fading the sound out; a volume target of -1 stops it.
void cBankMonitorInstance::StopSound()
{
    if (mFading) {
        return;
    }
    mActive = false;
    mFading = 1;
    switch (mMonitorType) {
    case MONITOR_BANK: // bank
        SNDSYS_entercritical();
        SNDautovol(mHandle, 25, -1);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI: // MIDI sequence
        SNDSYS_entercritical();
        SNDseqautovol(mHandle, 25, -1);
        SNDSYS_leavecritical();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", RestartSound__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
// Starts the instance's bank sound or MIDI sequence again, silent, with its own volume control.
void cBankMonitorInstance::RestartSound(cBankMonitor* Monitor)
{
    mActive = true;
    mFading = 0;
    switch (mMonitorType) {
    case MONITOR_BANK:
        Monitor->OPTS_Open();
        Monitor->OPTS_VolControl(mVolControl);
        Monitor->OPTS_Vol(0);
        SNDSYS_entercritical();
        mHandle = SNDBANK_play(mRestartBank, mRestartPatch, Monitor->OPTS_Current());
        SNDSYS_leavecritical();
        Monitor->OPTS_Close();
        break;
    case MONITOR_MIDI:
        Monitor->OPTS_Open();
        Monitor->OPTS_VolControl(mVolControl);
        Monitor->OPTS_Vol(0);
        SNDSYS_entercritical();
        mHandle = SNDMIDI_play(Monitor->OPTS_Current(), mRestartBank, mRestartPatch, -1);
        SNDSYS_leavecritical();
        Monitor->OPTS_Close();
        break;
    case MONITOR_STREAM: // streams are not restarted
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", CheckActive__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Stops the sound when the listener is beyond its radius and restarts it when back inside; a zero radius
// means no limit. Returns whether the sound is active.
bool cBankMonitorInstance::CheckActive(cBankMonitor* Monitor, float Radius)
{
    if (mRadius == 0.0f) {
        return true;
    }
    if (mActive) {
        if (Radius > mRadius) {
            StopSound();
            return false;
        }
        return true;
    }
    if (Radius < mRadius) {
        RestartSound(Monitor);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Update3D__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Repositions a playing sound and updates its pitch and volume; frees the slot once a faded sound is done.
void cBankMonitorInstance::Update3D(cBankMonitor* Monitor, float Time)
{
    if (mMonitorType == MONITOR_NONE) {
        return;
    }
    int Vol = 0;
    if (mMonitorType == MONITOR_STREAM) {
        SNDREQUESTSTATUS status;
        SNDSYS_entercritical();
        int result = SNDSTRM_requeststatus(mHandle, &status);
        SNDSYS_leavecritical();
        if (result <= 0 && status.state != 2) {
            return;
        }
    }
    if (Monitor->mPositionalEnable && mPosition) {
        SNDPLAYOPTS opts;
        float dist = EA::Math::fSqrt(Monitor->Calc3DPos(this, &opts));
        if (mExternalVol || CheckActive(Monitor, dist)) {
            float pitch;
            if (mLastDist != -1.0f && Monitor->mDopplerEnable) {
                pitch = Doppler(mLastDist - dist, Time);
            } else {
                pitch = 1.0f;
            }
            PosUpdate(opts.azimuth, opts.elevation);
            PitchUpdate(static_cast<int>(pitch * 4096.0f));
            if (mExternalVol) {
                Vol = mBaseVol;
            } else {
                if (mVanish == 0.0f) {
                    Vol = Dist2Vol(mBaseVol, dist, 30.0f);
                } else {
                    Vol = Dist2Vol(mBaseVol, dist, mVanish);
                }
                if (mMapToMaxVol != 127) {
                    Vol = Vol * 127 / mMapToMaxVol;
                    Vol = (Vol <? 127) >? 0;
                }
            }
        }
        Vol = (Vol <? 127) >? 0;
        mLastDist = dist;
    } else {
        Vol = mBaseVol;
    }
    if (!mFading) {
        if (mVolControl) {
            Vol = static_cast<int>(Vol * *mVolControl);
        }
        VolUpdate(Vol);
    } else if (DonePlaying()) {
        mHandle = -1;
        mFading = 0;
        mActive = false;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Pause__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Pause()
{
    if (!IsFree() && !mFading) {
        PitchUpdate(0);
        VolUpdate(0);
        if (mMonitorType == MONITOR_MIDI) {
            SNDseqpause(mHandle);
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Resume__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Resume()
{
    if (!IsFree()) {
        PitchUpdate(0x1000);
        if (mMonitorType == MONITOR_MIDI) {
            SNDseqresume(mHandle);
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Fade__20cBankMonitorInstancefib);
#ifdef SKIP_ASM
// Fades to a volume (0 to 127) over time (100 library ticks per second); volume -1 fades the sound out.
// Nothing happens once it is fading out.
void cBankMonitorInstance::Fade(float Duration, int Level, bool ResetMonitor)
{
    if (ResetMonitor) {
        mCloseStateLocked = true;
        mCloseOnEnd = true;
    }
    if (mFading) {
        return;
    }
    if (Level == -1) {
        mFading = 1;
    } else {
        Level = (Level <? 127) >? 0;
    }
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        if (Duration != 0.0f) {
            SNDautovol(mHandle, static_cast<int>(Duration * 100.0f), Level);
        } else {
            SNDvol(mHandle, Level);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        if (Duration != 0.0f) {
            SNDseqautovol(mHandle, static_cast<int>(Duration * 100.0f), Level);
        } else {
            SNDseqvol(mHandle, Level);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        if (mFading) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(Level);
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", __12cBankMonitori14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankMonitor::cBankMonitor(eSOUNDDEF_MODE audioMode) : cSoundSys(audioMode), cMonitor(audioMode)
{
    mReEntry = 0;
    mDopplerEnable = true;
    mPositionalEnable = true;
    mBankMonitorInstance = new ("mBankMonitorInstance", 0, 0) cBankMonitorInstance[64];
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_12cBankMonitor);
#ifdef SKIP_ASM
cBankMonitor::~cBankMonitor()
{
    delete[] mBankMonitorInstance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", FindFreeInstance__12cBankMonitori);
#ifdef SKIP_ASM
// The index of the which-th free instance (counting from 1), or -1.
int cBankMonitor::FindFreeInstance(int SkipCount)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].IsFree() && --SkipCount == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Create__12cBankMonitorii12eMonitorType);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_Create(int Handle, int BaseVol, eMonitorType Type)
{
    cBankMonitorInstance* Inst = 0;
    mReEntry++;
    int Index = FindFreeInstance(mReEntry);
    if (Index >= 0) {
        Inst = &mBankMonitorInstance[Index];
        Inst->Reset();
        Inst->SetType(Type);
        Inst->SetHandle(Handle);
        Inst->SetVolControl(OPTS_GetVolControl());
        Inst->SetBaseVol(BaseVol);
        Inst->SetPosition(OPTS_GetPos());
        Inst->SetCallback(OPTS_GetCallback());
        Inst->SetPtr(OPTS_GetPtr());
        Inst->SetViewport(OPTS_GetViewport());
        if (OPTS_GetStaticPos()) {
            Inst->SetStatic();
        }
        Inst->SetVanish(OPTS_GetVanish());
        Inst->SetRadius(OPTS_GetRadius());
        Inst->SetExternalVol(OPTS_GetExternalVol());
        Inst->SetMapToMaxVol(OPTS_GetMapToMaxVol());
        Inst->SetCloseOnEnd(OPTS_GetCloseOnEnd());
        Inst->SetVolMultiplier(-1.0f);
        Inst->SetTwoPlayerPan(OPTS_GetTwoPlayerPan());
        Inst->SetTwoPlayerSide(OPTS_GetTwoPlayerSide());
        if (OPTS_GetPos()) {
            Inst->SetLastDistance(this);
        }
        Inst->SetActive(Handle >= 0);
    } else {
        bxLogPrint("************* WARNING: Out of BankMonitor instances\n");
        switch (Type) {
        case MONITOR_BANK:
            SNDstop(Handle);
            break;
        case MONITOR_MIDI:
            SNDseqstop(Handle);
            break;
        }
    }
    mReEntry--;
    return Inst;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Pause__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Pause()
{
    mPaused = 1;
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Pause();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Resume__12cBankMonitor);
#ifdef SKIP_ASM
// Resumes every instance and clears the pause flag.
void cBankMonitor::BANKMONITOR_Resume()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Resume();
    }
    mPaused = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_FadeOut__12cBankMonitorif12eMonitorType);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, type);
    if (instance) {
        instance->Fade(fadeTime, -1, false);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Destroy__12cBankMonitori);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Destroy(int Index)
{
    mBankMonitorInstance[Index].Reset();
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll()
{
    for (int i = 0; i < 64; i++) {
        BANKMONITOR_Destroy(i);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitorPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].Calls(Callback)) {
            mBankMonitorInstance[i].Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAllWithPtr__12cBankMonitorPv);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAllWithPtr(void* Ptr)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].mPtr == Ptr) {
            mBankMonitorInstance[i].Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_GetHandle__12cBankMonitori12eMonitorType);
#ifdef SKIP_ASM
// The instance playing this handle, or 0.
cBankMonitorInstance* cBankMonitor::BANKMONITOR_GetHandle(int Handle, eMonitorType type)
{
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree() && mBankMonitorInstance[i].mMonitorType == type &&
            mBankMonitorInstance[i].mHandle == Handle) {
            return &mBankMonitorInstance[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_StopHandle__12cBankMonitorif12eMonitorType);
#ifdef SKIP_ASM
// A zero fade time stops the sound at once.
void cBankMonitor::BANKMONITOR_StopHandle(int Handle, float FadeTime, eMonitorType type)
{
    cBankMonitorInstance* Inst = BANKMONITOR_GetHandle(Handle, type);
    if (Inst) {
        if (FadeTime != 0.0f) {
            Inst->Fade(FadeTime, -1, true);
        } else {
            Inst->Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_StopBank__12cBankMonitorif);
#ifdef SKIP_ASM
// A zero fade time stops the sounds at once.
void cBankMonitor::BANKMONITOR_StopBank(int BankHandle, float FadeTime)
{
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree() && mBankMonitorInstance[i].mMonitorType == MONITOR_BANK
            && mBankMonitorInstance[i].mRestartBank == BankHandle) {
            if (FadeTime != 0.0f) {
                mBankMonitorInstance[i].Fade(FadeTime, -1, true);
            } else {
                mBankMonitorInstance[i].Reset();
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Active__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Active()
{
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree() && mBankMonitorInstance[i].mActive) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Used__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Used()
{
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree()) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_CameraChange__12cBankMonitor);
#ifdef SKIP_ASM
// Forgets every instance's last distance, so the Doppler shift doesn't jump on the new camera.
void cBankMonitor::BANKMONITOR_CameraChange()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].InvalidateDoppler();
    }
}
#endif

INCLUDE_RODATA("sound/bankmonitor", D_00483238);

INCLUDE_RODATA("sound/bankmonitor", D_00483250);

INCLUDE_RODATA("sound/bankmonitor", D_00483288);

