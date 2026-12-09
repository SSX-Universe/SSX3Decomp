#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C0C18", SNDPLATFORM_getvoicerange__FiPiT1);
#ifdef SKIP_ASM
extern unsigned char D_0050A918[];

// Gives the first voice and the end of the voice range for a rendermode bit: 8, 0x100 or 4.
void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end)
{
    if (rendermode & 0x8) {
        *first = 0;
        *end = D_0050A918[0];
    } else if (rendermode & 0x100) {
        *first = D_0050A8E8.sso.set.voicesspu;
        *end = D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu;
    } else if (rendermode & 0x4) {
        *first = D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu;
        *end = D_0050A8E8.Unknown17E;
    }
}
#endif
