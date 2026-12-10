#include "common.h"
#include "sound/banksys.h"
#include "sound/monitor.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00290358", Play2DCallbackWithPitchMult__8cBankSysP16cMonitorInstance);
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
