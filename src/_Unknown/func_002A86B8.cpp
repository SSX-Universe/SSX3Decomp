#include "common.h"
#include "snd.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/func_002A86B8", func_002A86B8__9cCrowdSys);
#ifdef SKIP_ASM
// The current level's 8-byte MIDIBANKS entry (cMidiSys::Unknown10, filled by func_002A8450): the bank, then the data.
static inline int& midiBank(cCrowdSys* sys, int inst)
{
    return *reinterpret_cast<int*>(sys->Unknown10 + inst * 8);
}
static inline char*& midiData(cCrowdSys* sys, int inst)
{
    return *reinterpret_cast<char**>(sys->Unknown10 + inst * 8 + 4);
}

// Plays the MIDI sequence of the current play-options level (cMidiSys_PlayMidi in the DevvyDont decomp; name kept
// func_): scales its volume, starts it when its bank is loaded and it has no radius, gives it a MIDI monitor, posts
// its echoes (func_002A8B28) and closes the level. Returns the sound handle, or -1.
// 96.53%, see docs/problematic_functions.md.
int cCrowdSys::func_002A86B8()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
    }
    int inst = mInst;
    int handle = -1;
    int bank = BANK_Handle(midiBank(this, inst));
    if (OPTS_GetRadius() == 0.0f && bank >= 0) {
        char* data = midiData(this, inst);
        SNDSYS_entercritical();
        handle = SNDMIDI_play(OPTS_Current(), reinterpret_cast<int>(data), bank, -1);
        SNDSYS_leavecritical();
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_MIDI);
    if (monitor) {
        monitor->SetMIDI(reinterpret_cast<int>(midiData(this, inst)), bank);
    }
    cDelayOpts* delay = OPTS_GetDelay();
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
            MONITOR_Create(delayTime,
                           reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(
                               &cCrowdSys::func_002A8B28),
                           OPTS_GetVolControl(), midiBank(this, inst), reinterpret_cast<int>(midiData(this, inst)),
                           vol, 0);
        }
    }
    OPTS_Close();
    return handle;
}
#endif
