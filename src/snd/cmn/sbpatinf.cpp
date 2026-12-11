#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbpatinf", SNDBANK_patchinfo);
#ifdef SKIP_ASM
// Reads a bank patch's sample format, attributes and description, then drops the attribute's timbre and user data
// copies that the read made. 0 on success, -8 when the bank or patch isn't valid (nflstreet2 sbpatinf.c has the
// signature (bank, patch, SndSampleFormat_t*, SndSampleAttr_t*, void* desc); snd.h keeps its callers' types).
int SNDBANK_patchinfo(int bank, int patch, SNDSAMPLEFORMAT* format, void* buffer, SNDPATCHINFO* info)
{
    SNDSAMPLEATTR* attributes = (SNDSAMPLEATTR*)buffer;
    void* ppatch;
    int i;

    if (SNDBANKI_valid(bank) < 0) {
        return -8;
    }
    ppatch = SNDBANKI_getppatch((BANKVER5*)sndgs.banklist[bank].phdr, patch);
    if (ppatch == 0) {
        return -8;
    }
    SNDSYS_entercritical();
    SNDI_patchtohdr(sndgs.banklist[bank].phdr, (TAGGEDPATCH*)ppatch, format, attributes, (SNDSAMPLEDESC*)info, 0);
    for (i = 0; i < format->channels; i++) {
        if (attributes->ptsdata[i] != 0) {
            SNDMEMI_free(attributes->ptsdata[i]);
            attributes->ptsdata[i] = 0;
            attributes->tsdatasize[i] = 0;
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
