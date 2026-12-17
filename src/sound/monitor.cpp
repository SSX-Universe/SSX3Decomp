#include "common.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/soundsys.h"

cMonitor* gMonitor = 0;
// The sound system, set by cSoundSys's constructor (PSP name).
cSoundSys* SoundSys = 0;

INCLUDE_ASM("sound/monitor", __16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::cMonitorInstance()
{
    mEnabled = 0;
    mCountReset = -1;
}
#endif

INCLUDE_ASM("sound/monitor", _$_16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::~cMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/monitor", Create__16cMonitorInstanceiPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
void cMonitorInstance::Create(int delayMs, int (cController::*callback)(cController&, cMonitorInstance*),
                              void* ptr, int data1, int data2, int data3, int data4)
{
    Reset();
    CountReset(delayMs);
    mCallback = callback;
    mPtr = ptr;
    mData1 = data1;
    mData2 = data2;
    mData3 = data3;
    mData4 = data4;
    Enable();
}
#endif

INCLUDE_ASM("sound/monitor", IsFree__16cMonitorInstance);
#ifdef SKIP_ASM
// A slot with no count to reload is free.
bool cMonitorInstance::IsFree()
{
    return mCountReset == -1;
}
#endif

INCLUDE_ASM("sound/monitor", Reset__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Reset()
{
    Disable();
    CountReset(-1);
}
#endif

INCLUDE_ASM("sound/monitor", CountReset__16cMonitorInstancei);
#ifdef SKIP_ASM
void cMonitorInstance::CountReset(int ms)
{
    mCountReset = ms;
    mCountdown = ms;
}
#endif

INCLUDE_ASM("sound/monitor", Enable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Enable()
{
    mEnabled = 1;
}
#endif

INCLUDE_ASM("sound/monitor", Disable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Disable()
{
    mEnabled = 0;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Callback__Fv);
#ifdef SKIP_ASM
void MONITOR_Callback()
{
    gMonitor->MONITOR_Update();
}
#endif

INCLUDE_ASM("sound/monitor", __8cMonitori14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// mPaused is left as it is on the PS2.
cMonitor::cMonitor(eSOUNDDEF_MODE audioMode)
    : cSoundSys(audioMode), cSndPlayOpts(audioMode), mCounter(0), mLastCounter(0), mReEntryCheck(0)
{
    gMonitor = this;
}
#endif

INCLUDE_ASM("sound/monitor", _$_8cMonitor);
#ifdef SKIP_ASM
cMonitor::~cMonitor()
{
    SNDSYS_remove100hzclient(MONITOR_Callback);
    gMonitor = 0;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_BeginMonitoring__8cMonitor);
#ifdef SKIP_ASM
// Starts the monitor's periodic update by registering its callback with the sound library.
void cMonitor::MONITOR_BeginMonitoring()
{
    SNDSYS_add100hzclient(MONITOR_Callback);
}
#endif

INCLUDE_RODATA("sound/monitor", _vt$10cSpeechSys);

INCLUDE_RODATA("sound/monitor", D_004838A0);

INCLUDE_RODATA("sound/monitor", D_004838C0);

INCLUDE_RODATA("sound/monitor", _vt$9cMusicSys);

INCLUDE_RODATA("sound/monitor", _vt$9cMusicSys$9cSoundSys);

INCLUDE_RODATA("sound/monitor", _vt$9cMusicSys$12cBankManager);

INCLUDE_RODATA("sound/monitor", _vt$18cSongConfiguration);

INCLUDE_RODATA("sound/monitor", D_00483998);

INCLUDE_RODATA("sound/monitor", D_004839B8);

INCLUDE_RODATA("sound/monitor", _vt$8cMidiSys$9cSoundSys);

INCLUDE_RODATA("sound/monitor", _vt$8cMidiSys$12cBankManager);

INCLUDE_RODATA("sound/monitor", D_00483A48);

INCLUDE_RODATA("sound/monitor", _vt$8cBankSys$9cSoundSys);

INCLUDE_RODATA("sound/monitor", _vt$8cBankSys$12cBankManager);

INCLUDE_RODATA("sound/monitor", D_00483AB8);

INCLUDE_RODATA("sound/monitor", D_00483AD8);

INCLUDE_RODATA("sound/monitor", _vt$9cAsyncSys);

INCLUDE_RODATA("sound/monitor", _vt$12cBankMonitor);

INCLUDE_RODATA("sound/monitor", D_00483B88);

INCLUDE_RODATA("sound/monitor", _vt$8cMonitor);

INCLUDE_RODATA("sound/monitor", D_00483BC0);

INCLUDE_ASM("sound/monitor", MONITOR_Update__8cMonitor);
#ifdef SKIP_ASM
// Counts the 100 Hz ticks while not paused.
void cMonitor::MONITOR_Update()
{
    if (!mPaused) {
        mCounter++;
    }
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_GetFreeInstance__8cMonitori);
#ifdef SKIP_ASM
int cMonitor::MONITOR_GetFreeInstance(int Count)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].IsFree()) {
            if (--Count == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
// Posts the callback in a free slot. Nested calls take successive free slots.
int cMonitor::MONITOR_Create(int delayMs, int (cController::*callback)(cController&, cMonitorInstance*), void* ptr,
                             int data1, int data2, int data3, int data4)
{
    int slot = MONITOR_GetFreeInstance(++mReEntryCheck);
    if (slot >= 0) {
        mMonitorInstance[slot].Create(delayMs, callback, ptr, data1, data2, data3, data4);
    }
    mReEntryCheck--;
    return slot;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Destroy__8cMonitori);
#ifdef SKIP_ASM
void cMonitor::MONITOR_Destroy(int slot)
{
    mMonitorInstance[slot].Reset();
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitor);
#ifdef SKIP_ASM
// Resets every instance.
void cMonitor::MONITOR_DestroyAll()
{
    for (int i = 0; i < 48; i++) {
        mMonitorInstance[i].Reset();
    }
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_i);
#ifdef SKIP_ASM
// Resets every monitor instance that calls back through callback. The PSP tests each slot with the inline
// cMonitorInstance::Calls(callback), which takes the callback by value (hence the copy and the bool here). The empty
// assert keeps GCC from turning the loop into a count-down.
void cMonitor::MONITOR_DestroyAll(int (cController::*callback)(cController&, cMonitorInstance*))
{
    for (int i = 0; i < 48; i++) {
        cMonitorInstance* inst = &mMonitorInstance[i];
        int (cController::*cb)(cController&, cMonitorInstance*) = callback;
        bool same = cb == inst->mCallback;
        if (same) {
            inst->Reset();
        }
        do {
        } while (0); // a release-build assert (i < 48)
    }
}
#endif

INCLUDE_RODATA("sound/monitor", D_00483BE0);

