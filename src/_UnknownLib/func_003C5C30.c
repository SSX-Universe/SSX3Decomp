#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5C30", func_003C5C30);
#ifdef SKIP_ASM
extern unsigned int sndoutputmode; // the output mode: 0 mono, 1 stereo, 4 and 5 DTS 4.0 and 5.1, 8 Dolby Pro Logic II
extern int sndheap;          // the sound heap
extern int sndheapsize;          // its size

int SNDSYSI_init(int heap, int heapSize, int headerVersion) __asm__("SNDSYSI_init__FPvii");

// Starts the sound system with the selected output mode, in the heap set up earlier (System_Init in the DevvyDont
// decomp; name kept func_). Builds the render-mode list (0x24 and 0x28 always, 0x120 with IOP-CPU voices, and 0x44, 0x140,
// 0x48 for Dolby Pro Logic II), picks the output channels and S/PDIF mode from the output mode, then applies the options
// and starts the sound system.
int func_003C5C30(int headerVersion)
{
    struct SNDSYSOPTS info;
    int mainRate;
    int ia;

    SNDSYS_getopts(&info);
    info.set.numrendermodes = 0;
    if (sndoutputmode == 8) {
        info.set.rendermode[0] = 68;
        info.set.numrendermodes = 1;
    }
    info.set.rendermode[info.set.numrendermodes] = 36;
    info.set.numrendermodes += 1;
    if (info.set.voicesiopcpu != 0) {
        if (sndoutputmode == 8) {
            info.set.rendermode[info.set.numrendermodes] = 320;
            info.set.numrendermodes += 1;
        }
        info.set.rendermode[info.set.numrendermodes] = 288;
        info.set.numrendermodes += 1;
    }
    if (sndoutputmode == 8) {
        info.set.rendermode[info.set.numrendermodes] = 72;
        info.set.numrendermodes += 1;
    }
    info.set.rendermode[info.set.numrendermodes] = 40;
    info.set.outputspdifmode = 1;
    info.set.outputlfe = 0;
    info.set.numrendermodes += 1;
    switch (sndoutputmode) {
    case 0:
        info.set.outputchannels = 1;
        break;
    case 4:
        info.set.outputchannels = 4;
        info.set.outputspdifmode = 2;
        break;
    case 5:
        info.set.outputchannels = 5;
        info.set.outputspdifmode = 2;
        break;
    case 1:
    case 8:
        info.set.outputchannels = 2;
        break;
    }
    ia = info.set.outputrate;
    mainRate = ia & 0xFFFF;
    if (mainRate != info.set.outputrateiopcpu && (mainRate != 36000 || info.set.outputrateiopcpu != 24000)) {
        info.set.outputrateiopcpu = ia;
    }
    SNDSYS_setopts(&info);
    SNDSYSI_init(sndheap, sndheapsize, headerVersion);
    return 0;
}
#endif
