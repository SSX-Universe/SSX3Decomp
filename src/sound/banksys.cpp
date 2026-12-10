#include "common.h"
#include "bx/memman.h"
#include "sound/banksys.h"
#include "sound/monitor.h"
#include "sound/ssxaudio.h"

// The one bank system (set by its constructor).
extern cBankSys* gBankSys;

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
    static_cast<cSSXAudio*>(gBankSys)->func_002906B8();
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
    static_cast<cSSXAudio*>(gBankSys)->func_002906B8();
    return 1;
}
#endif
