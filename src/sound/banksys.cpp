#include "common.h"
#include "bx/memman.h"
#include "sound/banksys.h"
#include "sound/monitor.h"
#include "sound/ssxaudio.h"
#include "snd.h"

// The one bank system (set by its constructor).
extern cBankSys* gBankSys;

#ifdef SKIP_ASM
// .sdata just before this file's piece in retail: it stays in the asm piece (with it the C++ piece outgrows retail's).
cBankSys* gBankSys = 0;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3668[] = "mBank";
char D_004A3670[] = "mPath";
#endif

INCLUDE_ASM("sound/banksys", __8cBankSysii14eSOUNDDEF_MODE);

#ifdef SKIP_ASM
cBankSys::cBankSys(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode)
{
    gBankSys = this;
    mBank = new ("mBank", 0, 0) int[4];
    mPatch = new ("mPath", 0, 0) int[4];
}
#endif

// The one bank system (set by its constructor, cleared here).
extern cBankSys* gBankSys;

INCLUDE_ASM("sound/banksys", _$_8cBankSys);
#ifdef SKIP_ASM
cBankSys::~cBankSys()
{
    delete[] mBank;
    delete[] mPatch;
    gBankSys = 0;
}
#endif

INCLUDE_ASM("sound/banksys", Play2DCallback__8cBankSysP16cMonitorInstance);
#ifdef SKIP_ASM
// The monitor callback of a delayed 2D sound: plays patch mData2 of bank mData1 at volume mData3 under the volume
// control in mPtr (PSP name). The last call is the PSP's cBankSys::SFX_End.
int cBankSys::Play2DCallback(cMonitorInstance* instance)
{
    gBankSys->SFX_Begin(instance->mData1, instance->mData2);
    gBankSys->OPTS_VolControl(static_cast<float*>(instance->mPtr));
    gBankSys->OPTS_Vol(instance->mData3);
    gBankSys->SFX_End();
    return 1;
}
#endif

INCLUDE_ASM("sound/banksys", Play2DCallbackWithPitchMult__8cBankSysP16cMonitorInstance);
#ifdef SKIP_ASM
// The monitor callback of a delayed 2D sound with a pitch: like Play2DCallback (patch mData2 of bank mData1 at volume
// mData3 under the volume control in mPtr), with mData4 as the pitch multiplier (PSP name).
int cBankSys::Play2DCallbackWithPitchMult(cMonitorInstance* instance)
{
    gBankSys->SFX_Begin(instance->mData1, instance->mData2);
    gBankSys->OPTS_VolControl(static_cast<float*>(instance->mPtr));
    gBankSys->OPTS_Vol(instance->mData3);
    gBankSys->OPTS_PitchMult(instance->mData4);
    gBankSys->SFX_End();
    return 1;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_End__8cBankSys);
#ifdef SKIP_ASM
// Plays the current play-options level's patch from its bank and closes the level (the PSP's cBankSys::SFX_End; see
// docs/unnamed_symbols.md): scales the volume, starts the sound, and unless it failed with close-on-end set, gives it
// a bank monitor and posts its echoes (Play2DCallback). Returns the sound handle, or -1.
int cBankSys::SFX_End()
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
