#include "common.h"
#include "eekernel.h"
#include "eamath.h"
#include "_Unknown/tUnknownVu0Patch.h"

INCLUDE_ASM("_Unknown/func_00391360", UploadProgramChainB__16tUnknownVu0Patch);
#ifdef SKIP_ASM
// The VU0 microprogram chain (data, no source name).
extern char D_0043CCA0[];

// Uploads the VU0 microprogram chain D_0043CCA0 through the VIF0 DMA channel (D0) and waits for it (devvy:
// vu0_uploadProgramChainB).
void tUnknownVu0Patch::UploadProgramChainB()
{
    while (*(volatile unsigned int*)0x10008000 & 0x100) {
    }
    *(volatile unsigned int*)0x10008030 = (unsigned int)D_0043CCA0;
    *(volatile unsigned int*)0x10008020 = 0;
    *(volatile unsigned int*)0x10008000 = 0x104;
    while (*(volatile unsigned int*)0x10008000 & 0x100) {
    }
    FlushCache(0);
}
#endif
