#include "common.h"
#include "snd.h"
#include "sound/banksys.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002906B8", func_002906B8__9cSSXAudio);
#ifdef SKIP_ASM
// Plays the current play-options level's patch from its bank and closes the level (the PSP's cBankSys::SFX_End; see
// docs/unnamed_symbols.md): scales the volume, starts the sound, and unless it failed with close-on-end set, gives it
// a bank monitor and posts its echoes (Play2DCallback). Returns the sound handle, or -1.
// 92.72%, see docs/problematic_functions.md.
int cSSXAudio::func_002906B8()
{
    cBankSys* sys = this; // the PSP SFX_End is a cBankSys method: everything goes through its virtual base pointer
    int baseVol = sys->OPTS_GetVol();
    if (sys->OPTS_GetPos()) {
        sys->OPTS_Vol(0);
    } else if (sys->OPTS_GetVolControl()) {
        sys->OPTS_ScaleVol(*sys->OPTS_GetVolControl());
    }
    int inst = sys->mInst;
    SNDSYS_entercritical();
    int handle = SNDBANK_play(sys->BANK_Handle(sys->mBank[inst]), sys->mPatch[inst], sys->OPTS_Current());
    SNDSYS_leavecritical();
    if (handle >= 0 || !sys->OPTS_GetCloseOnEnd()) {
        cBankMonitorInstance* monitor = sys->BANKMONITOR_Create(handle, baseVol, MONITOR_BANK);
        if (monitor) {
            monitor->SetBank(sys->BANK_Handle(sys->mBank[inst]), sys->mPatch[inst]);
        }
        cDelayOpts* delay = sys->OPTS_GetDelay();
        if (delay->mCount > 0) {
            int delayTime = 0;
            int vol = baseVol * delay->mLevel / 100;
            while (delay->mCount > 0) {
                delay->mCount--;
                delayTime += delay->mTime;
                vol = vol * delay->mFeedback / 100;
                if (vol > 0x7F) {
                    vol = 0x7F;
                }
                if (vol < 0) {
                    vol = 0;
                }
                if (vol == 0) {
                    break;
                }
                sys->MONITOR_Create(delayTime,
                               reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(
                                   &cBankSys::Play2DCallback),
                               sys->OPTS_GetVolControl(), sys->mBank[inst], sys->mPatch[inst], vol, 0);
            }
        }
    }
    sys->OPTS_Close();
    return handle;
}
#endif
