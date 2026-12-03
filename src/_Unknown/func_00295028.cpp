#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_00295028", PlayHistoryExists__9cSSXAudioii);
#ifdef SKIP_ASM
// Whether the history holds a sound for this instance and mesh that is still playing (or had no handle).
int cSSXAudio::PlayHistoryExists(int instance, int mesh)
{
    int used = mPlayHistory.Used();
    for (int i = 0; i < used; i += 5) {
        int entryInstance = mPlayHistory.Peek(i);
        int entryMesh = mPlayHistory.Peek(i + 4);
        if (instance != entryInstance || mesh != entryMesh) {
            continue;
        }
        int handle = mPlayHistory.Peek(i + 1);
        if (handle == 0 || GetStreamSys()->BANKMONITOR_GetHandle(handle, MONITOR_BANK)) {
            return 1;
        }
    }
    return 0;
}
#endif
