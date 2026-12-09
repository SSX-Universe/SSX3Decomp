#include "common.h"
#include "snd.h"

extern char* D_0044DD3C[]; // the IOP module path (reached by address, not $gp)

INCLUDE_ASM("_UnknownLib/func_003C0C90", SNDPLATFORM_outputcaps__Fv);
#ifdef SKIP_ASM
// 67.88%: same behaviour, the stores come out in another order (see docs/problematic_functions.md).
// Fills in the output capabilities and the default set-up values (48 SPU voices, 3 render modes, a 48 kHz output).
// Returns 0.
int SNDPLATFORM_outputcaps()
{
    SNDSYSCAP* cap = reinterpret_cast<SNDSYSCAP*>(sndgs.sso.cap);
    cap->Unknown00 = 0x5dc0;
    cap->Unknown06 = 0x20;
    cap->Unknown07 = 0x10;
    cap->Unknown05 = 5;
    cap->Unknown13 = 6;
    sndgs.sso.set.rendermode[0] = 0x28;
    sndgs.sso.set.rendermode[1] = 0x24;
    sndgs.sso.set.rendermode[2] = 0x120;
    sndgs.sso.set.voicesspu = 0x30;
    sndgs.sso.set.outputchannels = 2;
    sndgs.sso.set.iopmodulepath = D_0044DD3C[0];
    cap->Unknown08 = 0x30;
    cap->Unknown1A = 0x48;
    cap->Unknown1C = 0x44;
    cap->Unknown1E = 0x140;
    sndgs.sso.set.numrendermodes = 3;
    sndgs.sso.set.maxstreams = 8;
    sndgs.sso.set.outputrateiopcpu = 0xbb80;
    sndgs.sso.set.loadiopmodules = 1;
    cap->Unknown0C = 0;
    cap->Unknown02 = 0xbb80;
    cap->Unknown04 = 1;
    sndgs.sso.set.outputspdifmode = 1;
    cap->Unknown14 = 0x28;
    cap->Unknown16 = 0x24;
    cap->Unknown18 = 0x120;
    sndgs.sso.set.useeax = 0;
    sndgs.sso.set.voicesmaincpu = 8;
    sndgs.sso.set.voicesiopcpu = 8;
    sndgs.sso.set.outputrate = 0xbb80;
    sndgs.sso.set.routemaincpufxtoiopcpu = 0;
    sndgs.sso.set.resamplequality = 0x19;
    sndgs.sso.set.iopcpuresamplequality = 0x19;
    sndgs.sso.set.virtualspkrcfg3d[4][1] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[4][2] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[4][3] = 0xa000;
    sndgs.sso.set.virtualspkrcfg3d[3][0] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[3][1] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[3][2] = 0xa000;
    sndgs.sso.set.virtualspkrcfg3d[4][4] = 0xe000;
    sndgs.sso.set.virtualspkrcfg3d[1][0] = 0x4000;
    sndgs.sso.set.virtualspkrcfg3d[1][1] = 0xc000;
    sndgs.sso.set.virtualspkrcfg3d[2][0] = 0x2aaa;
    sndgs.sso.set.virtualspkrcfg3d[2][1] = 0x8000;
    sndgs.sso.set.virtualspkrcfg3d[2][2] = 0xd555;
    sndgs.sso.set.virtualspkrcfg3d[0][0] = 0;
    sndgs.sso.set.virtualspkrcfg3d[3][3] = 0xe000;
    sndgs.sso.set.virtualspkrcfg3d[4][0] = 0;
    return 0;
}
#endif
