// descriptive file name: no PSP, FIFA 2005, NASCAR 2005, GoldenEye or MoH object holds SNDmemlargest. It follows
// smemlmt and has its shape (a critical-section wrapper), so it keeps that file's plain public-API linkage.
#include "common.h"

INCLUDE_ASM("snd/cmn/smemlargest", SNDmemlargest);
#ifdef SKIP_ASM
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
int SNDDRV_memlargest(int* base);

int SNDmemlargest(int* base)
{
    int size;
    SNDSYS_entercritical();
    size = SNDDRV_memlargest(base);
    SNDSYS_leavecritical();
    return size;
}
#endif
