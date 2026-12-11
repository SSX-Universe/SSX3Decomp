#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5C30", Init__Q23Snd6Systemi);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;
extern void* sndheap;
extern int sndheapsize;
int SNDSYSI_init(void* heap, int heapSize, int headerVersion);

// Starts the sound system with the selected output mode, in the heap set up earlier. Builds the render-mode list
// (0x24 and 0x28 always, 0x120 with IOP-CPU voices, and 0x44, 0x140, 0x48 for Dolby Pro Logic II), picks the output
// channels and S/PDIF mode from the output mode, then applies the options and starts the sound system.
Snd::Result Snd::System::Init(const int headerversion)
{
    SNDSYSOPTS sso;
    int mainRate;
    int ia;
    SNDSYS_getopts(&sso);
    sso.set.numrendermodes = 0;
    if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
        sso.set.rendermode[0] = 68;
        sso.set.numrendermodes = 1;
    }
    sso.set.rendermode[sso.set.numrendermodes] = 36;
    sso.set.numrendermodes += 1;
    if (sso.set.voicesiopcpu != 0) {
        if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
            sso.set.rendermode[sso.set.numrendermodes] = 320;
            sso.set.numrendermodes += 1;
        }
        sso.set.rendermode[sso.set.numrendermodes] = 288;
        sso.set.numrendermodes += 1;
    }
    if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
        sso.set.rendermode[sso.set.numrendermodes] = 72;
        sso.set.numrendermodes += 1;
    }
    sso.set.rendermode[sso.set.numrendermodes] = 40;
    sso.set.outputspdifmode = 1;
    sso.set.outputlfe = 0;
    sso.set.numrendermodes += 1;
    switch (sndoutputmode) {
    case OUTPUTMODE_MONO:
        sso.set.outputchannels = 1;
        break;
    case OUTPUTMODE_DTS4POINT0:
        sso.set.outputchannels = 4;
        sso.set.outputspdifmode = 2;
        break;
    case OUTPUTMODE_DTS5POINT1:
        sso.set.outputchannels = 5;
        sso.set.outputspdifmode = 2;
        break;
    case OUTPUTMODE_STEREO:
    case OUTPUTMODE_PROLOGIC2:
        sso.set.outputchannels = 2;
        break;
    }
    ia = sso.set.outputrate;
    mainRate = ia & 0xFFFF;
    if (mainRate != sso.set.outputrateiopcpu && (mainRate != 36000 || sso.set.outputrateiopcpu != 24000)) {
        sso.set.outputrateiopcpu = ia;
    }
    SNDSYS_setopts(&sso);
    SNDSYSI_init(sndheap, sndheapsize, headerversion);
    return RESULT_OK;
}
#endif
