#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_entercritical);
#ifdef SKIP_ASM
void SNDSYS_entercritical()
{
    D_0044C46C();
    D_0050A8E8.incritical++;
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_leavecritical);
#ifdef SKIP_ASM
void SNDSYS_leavecritical()
{
    D_0050A8E8.incritical--;
    D_0044C470();
}
#endif
