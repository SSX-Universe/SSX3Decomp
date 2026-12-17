#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sgettag", SNDI_gettag__FP10SNDTAGINFO);
#ifdef SKIP_ASM
int SNDI_gettag(SNDTAGINFO* psti)
{
    while (*psti->ptag == 0xFC) {
        psti->ptag++;
    }
    psti->tagtype = *psti->ptag;
    if (psti->tagtype == 0xFF) {
        return 0;
    }
    psti->ptag++;
    if (psti->tagtype == 0xFD) {
        return 1;
    }
    if (psti->tagtype == 0xFE) {
        return 1;
    }
    psti->tagsize = *psti->ptag;
    if (psti->tagsize == 0xFF) {
        psti->tagsize = SNDI_getb(psti->ptag + 1, 4);
        psti->ptag += 4;
    }
    psti->ptag++;
    psti->tagptr = psti->ptag;
    if (psti->tagsize <= 4) {
        psti->tagval = SNDI_getb(psti->ptag, psti->tagsize);
    }
    psti->ptag += psti->tagsize;
    return 1;
}
#endif
