#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/cmn/sgparse", SNDI_patchtohdrgen__FPvPQ29Sndgendef14GENTAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESC);
#ifdef SKIP_ASM
/* Reads a generic ("GSTR") patch's sample format, attributes and description (FIFA 2005 sgparse.o and the
   PSP sgparse.cpp.obj: SNDI_patchtohdrgen; the patch type GENTAGGEDPATCH is in the PSP DWARF, in namespace Sndgendef in
   the FIFA 2005, NASCAR 2005, MOH and GoldenEye GameCube symbols). The common tag values and platform tag pointers are collected but not used. */
void SNDI_patchtohdrgen(void* unused, Sndgendef::GENTAGGEDPATCH* patch, SNDSAMPLEFORMAT* hdr, SNDSAMPLEATTR* out,
                        SNDSAMPLEDESC* extra)
{
    int commonVals[43];
    void* commonPtrs[43];
    int platformVals[46];
    void* platformPtrs[46];
    SNDTAGINFO rec;
    int i;
    int k;

    k = 0;
    memset(hdr, 0, 4);
    memset(out, 0, 104);
    memset(extra, 0, 0x1C);
    SND_attrsetdef(out);
    rec.ptag = reinterpret_cast<unsigned char*>(patch) + 8;
    for (i = 42; i >= 0; i--) {
        commonPtrs[i] = 0;
    }
    for (i = 45; i >= 0; i--) {
        platformPtrs[i] = 0;
    }
    platformVals[2] = 1;
    platformVals[4] = 48000;
    platformVals[0x20] = 10;
    platformVals[5] = 0;
    while (SNDI_gettag(&rec) != 0) {
        if (rec.tagtype < 43) {
            commonVals[rec.tagtype] = rec.tagval;
            commonPtrs[rec.tagtype] = rec.tagptr;
            if (rec.tagtype == 20) {
                out->puserdata[k] = rec.tagptr;
                out->userdatasize[k] = rec.tagsize;
                k++;
            }
        } else if ((unsigned int)(rec.tagtype - 0x80) >= 46) {
            if (rec.tagtype != 0xFE) {
                continue;
            }
            break;
        } else {
            platformVals[rec.tagtype - 0x80] = rec.tagval;
            platformPtrs[rec.tagtype - 0x80] = rec.tagptr;
        }
    }
    hdr->channels = platformVals[2];
    hdr->samplerep = platformVals[0x20];
    hdr->samplerate = platformVals[4];
    extra->totalframes = platformVals[5];
    out->rendermode = 4;
    out->platformver = 3;
    for (i = 0; i < hdr->channels; i++) {
        out->azimuth[i] = sndgs.srcchancfg3d[hdr->channels - 1][i];
    }
}
#endif
