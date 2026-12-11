#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BC930", SNDSYS_linkdtsencoder);
#ifdef SKIP_ASM
void DTSENC_getbuffersize();
void DTSENC_init();
void DTSENC_encodeframe();
extern void (*snddtsgetsizes[])();
extern void (*snddtsinit[])();
extern void (*snddtsencode[])();

void SNDSYS_linkdtsencoder()
{
    snddtsgetsizes[0] = DTSENC_getbuffersize;
    snddtsinit[0] = DTSENC_init;
    snddtsencode[0] = DTSENC_encodeframe;
}
#endif
