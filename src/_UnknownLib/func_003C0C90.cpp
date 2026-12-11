#include "common.h"
#include "snd.h"

extern char* snddrvmodulepath[]; // the IOP module path (reached by address, not $gp)

INCLUDE_ASM("_UnknownLib/func_003C0C90", SNDPLATFORM_outputcaps__Fv);
#ifdef SKIP_ASM
// Fills in the output capabilities and the default set-up values (48 SPU voices, 3 render modes, a 48 kHz output).
// Returns 0.
int SNDPLATFORM_outputcaps()
{
    SNDSYSCAP* cap = reinterpret_cast<SNDSYSCAP*>(sndgs.sso.cap);
    cap->Unknown0C = 0;
    cap->Unknown00 = 24000;
    cap->Unknown06 = 0x20;
    cap->Unknown02 = 48000;
    cap->Unknown07 = 0x10;
    cap->Unknown05 = 5;
    cap->Unknown04 = 1;
    sndgs.sso.set.outputspdifmode = 1;
    cap->Unknown08 = 0x30;
    cap->Unknown14 = 40;
    cap->Unknown13 = 6;
    sndgs.sso.set.useeax = 0;
    sndgs.sso.set.voicesmaincpu = 8;
    cap->Unknown1A = 72;
    cap->Unknown16 = 36;
    cap->Unknown1C = 68;
    cap->Unknown18 = 288;
    sndgs.sso.set.voicesiopcpu = 8;
    sndgs.sso.set.rendermode[0] = 40;
    sndgs.sso.set.rendermode[1] = 36;
    sndgs.sso.set.outputrate = 48000;
    cap->Unknown1E = 320;
    sndgs.sso.set.numrendermodes = 3;
    sndgs.sso.set.rendermode[2] = 288;
    sndgs.sso.set.voicesspu = 0x30;
    sndgs.sso.set.maxstreams = 8;
    sndgs.sso.set.outputrateiopcpu = 48000;
    sndgs.sso.set.outputchannels = 2;
    sndgs.sso.set.routemaincpufxtoiopcpu = 0;
    sndgs.sso.set.resamplequality = 25;
    sndgs.sso.set.loadiopmodules = 1;
    sndgs.sso.set.iopmodulepath = snddrvmodulepath[0];
    sndgs.sso.set.iopcpuresamplequality = 25;
    sndgs.sso.set.virtualspkrcfg3d[0][0] = 0;
    sndgs.sso.set.virtualspkrcfg3d[1][0] = 0x4000;
    sndgs.sso.set.virtualspkrcfg3d[1][1] = 0xC000;
    sndgs.sso.set.virtualspkrcfg3d[2][0] = 10922;
    sndgs.sso.set.virtualspkrcfg3d[2][1] = 0x8000;
    sndgs.sso.set.virtualspkrcfg3d[2][2] = 54613;
    sndgs.sso.set.virtualspkrcfg3d[3][0] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[3][1] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[3][2] = 40960;
    sndgs.sso.set.virtualspkrcfg3d[3][3] = 0xE000;
    sndgs.sso.set.virtualspkrcfg3d[4][0] = 0;
    sndgs.sso.set.virtualspkrcfg3d[4][1] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[4][2] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[4][3] = 40960;
    sndgs.sso.set.virtualspkrcfg3d[4][4] = 0xE000;
    return 0;
}
#endif
