#include "common.h"
#include "sound/bankmanager.h"
#include "sound/controller.h"
#include "sound/monitor.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("sound/controller", __11cControlleriii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// 99.81%: same code; retail reuses the three base classes' primary vtables (docs/problematic_functions.md).
cController::cController(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode)
    : cSoundSys(audioMode), cBankManager(MaxBanks, audioMode), cStreamSys(MaxBanks, MaxStreams, audioMode),
      cCrowdSys(MaxBanks, MaxStreams, audioMode), cMusicSys(MaxBanks, MaxStreams, audioMode),
      cSpeechSys(MaxBanks, MaxStreams, audioMode)
{
    Unknown5720 = 0;
}
#endif

INCLUDE_ASM("sound/controller", _$_11cController);
#ifdef SKIP_ASM
// Matches as the implicit destructor the compiler emits with the constructor above: declaring it in the class
// changes the vtables it stores (99.08%), so there is no body here.
#endif

INCLUDE_ASM("sound/controller", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
// Runs the instance's per-update callback, then positions the sound with the bank manager of the controller.
// Retail reads it as cSSXAudio's: [controller+0x118] (cMusicSys's pointer to the virtual cStreamSys), then that
// object's first word (cStreamSys's pointer to the virtual cBankManager). The plain conversion through the
// hierarchy, static_cast<cBankManager*>(controller), uses cBankSys's own pointer at controller+0x0 instead (96.65%),
// and every route through cSSXAudio (GetStreamSys, GetBankManager, static_cast to cBankMonitor) lets GCC turn the
// cBankMonitor null check into a movz (93.92%); so the two loads are written out raw.
void cBankMonitorInstance::Update(cController* Monitor, float Time)
{
    if (IsFree()) {
        return;
    }
    if (Time > 0.0f) {
        if (mCallback != 0) {
            (Monitor->*mCallback)(this, Time);
        }
        Update3D(Monitor != 0 ? **reinterpret_cast<cBankManager***>(reinterpret_cast<char*>(Monitor) + 0x118) : 0, Time);
    }
}
#endif

INCLUDE_ASM("sound/controller", BANKMONITOR_Update__11cControllerf);
#ifdef SKIP_ASM
// Updates every bank monitor instance; time stands still for them while the monitor is paused.
void cController::BANKMONITOR_Update(float Time)
{
    if (mPaused) {
        Time = 0.0f;
    }
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Update(this, Time);
    }
}
#endif

INCLUDE_ASM("sound/controller", Update__16cMonitorInstanceP11cController);
#ifdef SKIP_ASM
void cMonitorInstance::Update(cController* ControlPtr)
{
    if (mEnabled == 0) {
        return;
    }
    mCountdown -= 10;
    if (mCountdown < 5) {
        // Retail passes only the slot: the callbacks stored here take a cMonitorInstance* alone.
        if ((ControlPtr->*reinterpret_cast<int (cController::*)(cMonitorInstance*)>(mCallback))(this) != 0) {
            Reset();
        } else {
            mCountdown += mCountReset;
        }
    }
}
#endif

INCLUDE_ASM("sound/controller", MONITOR_Update__11cController);
#ifdef SKIP_ASM
// Unless monitoring is paused, runs the monitor's own update and then every callback slot on this controller.
void cController::MONITOR_Update()
{
    if (!MONITOR_Paused()) {
        cMonitor::MONITOR_Update();
        for (int i = 0; i < 48; i++) {
            mMonitorInstance[i].Update(this);
        }
    }
}
#endif

INCLUDE_ASM("sound/controller", Update__11cControllerf);
#ifdef SKIP_ASM
// The audio update (unnamed): the async loader, the crowd, the bank monitors, the music, the speech and the
// streams.
void cController::Update(float Time)
{
    cBankManager* banks = cMusicSys::GetBankManager();
    banks->ASYNCSYS_Update();
    cCrowdSys::CROWD_Update();
    cMusicSys::GetBankManager()->BANKMONITOR_Update(Time);
    cMusicSys::MUSIC_Update();
    cSpeechSys::SPEECH_Update();
    cMusicSys::STREAM_Update();
}
#endif
