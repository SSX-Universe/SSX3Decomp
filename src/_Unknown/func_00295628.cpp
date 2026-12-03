#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_00295628", PlayHistoryAdd__9cSSXAudioiiiii);
#ifdef SKIP_ASM
// Adds an entry, first dropping (and stopping) the oldest when the history is full.
void cSSXAudio::PlayHistoryAdd(int instance, int handle, int time, int unknown, int mesh)
{
    if (mPlayHistory.Full()) {
        mPlayHistory.Pop();
        GetStreamSys()->BANKMONITOR_StopHandle(mPlayHistory.Pop(), 0.0f, MONITOR_BANK);
        mPlayHistory.Pop();
        mPlayHistory.Pop();
        mPlayHistory.Pop();
    }
    mPlayHistory.Push(instance);
    mPlayHistory.Push(handle);
    mPlayHistory.Push(time);
    mPlayHistory.Push(unknown);
    mPlayHistory.Push(mesh);
}
#endif
