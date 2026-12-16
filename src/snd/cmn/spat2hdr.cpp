#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/cmn/spat2hdr", SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESCPUc);
#ifdef SKIP_ASM
/* Reads a patch's sample format, attributes and description from its tags. */
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* hdr, SNDSAMPLEATTR* out, SNDSAMPLEDESC* extra,
                     unsigned char* isGstr)
{
    unsigned char* src = (unsigned char*)patch;
    SNDTAGINFO rec;
    int vals[6];
    int n;
    int flags;
    char **ref;
    int ch;

    memset(vals, 0, 0x18);
    n = 0;
    flags = 8;
    memset(hdr, 0, 4);
    ref = 0;
    memset(out, 0, 104);
    memset(extra, 0, 0x1C);
    if (!(src[0] == 'P' && src[1] == 'T') && src[0] == 'G' && src[1] == 'S' && src[2] == 'T' && src[3] == 'R') {
        SNDI_patchtohdrgen(0, reinterpret_cast<Sndgendef::GENTAGGEDPATCH*>(src), hdr, out, extra);
        if (isGstr) {
            *isGstr = 1;
        }
        return;
    }
    if (isGstr) {
        *isGstr = 0;
    }
    SND_attrsetdef(out);
    rec.ptag = src + 4;
    hdr->samplerate = 22050;
    hdr->channels = 1;
    hdr->samplerep = 5;
    extra->totalframes = 0;
    while (SNDI_gettag(&rec)) {
        if (rec.tagtype == 160) {
            hdr->samplerep = rec.tagval;
        } else if (rec.tagtype == 156) {
            vals[0] = rec.tagval;
        } else if (rec.tagtype == 157) {
            vals[1] = rec.tagval;
        } else if (rec.tagtype == 158) {
            vals[2] = rec.tagval;
        } else if (rec.tagtype == 159) {
            vals[3] = rec.tagval;
        } else if (rec.tagtype == 166) {
            vals[4] = rec.tagval;
        } else if (rec.tagtype == 167) {
            vals[5] = rec.tagval;
        } else if (rec.tagtype == 152) {
            out->ptsdata[0] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[0], rec.tagptr, rec.tagsize);
            out->tsdatasize[0] = rec.tagsize;
        } else if (rec.tagtype == 153) {
            out->ptsdata[1] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[1], rec.tagptr, rec.tagsize);
            out->tsdatasize[1] = rec.tagsize;
        } else if (rec.tagtype == 154) {
            out->ptsdata[2] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[2], rec.tagptr, rec.tagsize);
            out->tsdatasize[2] = rec.tagsize;
        } else if (rec.tagtype == 155) {
            out->ptsdata[3] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[3], rec.tagptr, rec.tagsize);
            out->tsdatasize[3] = rec.tagsize;
        } else if (rec.tagtype == 164) {
            out->ptsdata[4] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[4], rec.tagptr, rec.tagsize);
            out->tsdatasize[4] = rec.tagsize;
        } else if (rec.tagtype == 165) {
            out->ptsdata[5] = SNDMEMI_allocz(rec.tagsize);
            func_003C51E8(out->ptsdata[5], rec.tagptr, rec.tagsize);
            out->tsdatasize[5] = rec.tagsize;
        } else if (rec.tagtype == 0x80) {
            out->platformver = rec.tagval;
        } else if (rec.tagtype == 130) {
            hdr->channels = rec.tagval;
        } else if (rec.tagtype == 132) {
            hdr->samplerate = rec.tagval;
        } else if (rec.tagtype == 133) {
            extra->totalframes = rec.tagval;
        } else if (rec.tagtype == 138) {
            ref = (char **)rec.tagptr;
        } else if (rec.tagtype == 19) {
            out->fxlevel0 = rec.tagval;
        } else if (rec.tagtype == 10) {
            out->bendrange = rec.tagval;
        } else if (rec.tagtype == 0x06) {
            out->priority = rec.tagval;
        } else if (rec.tagtype == 140) {
            flags = rec.tagval;
        } else if (rec.tagtype == 136) {
            extra->psamples[0] = (void *)rec.tagval;
        } else if (rec.tagtype == 137) {
            extra->psamples[1] = (void *)rec.tagval;
        } else if (rec.tagtype == 148) {
            extra->psamples[2] = (void *)rec.tagval;
        } else if (rec.tagtype == 149) {
            extra->psamples[3] = (void *)rec.tagval;
        } else if (rec.tagtype == 162) {
            extra->psamples[4] = (void *)rec.tagval;
        } else if (rec.tagtype == 163) {
            extra->psamples[5] = (void *)rec.tagval;
        } else if (rec.tagtype == 20) {
            out->puserdata[n] = rec.tagptr;
            out->userdatasize[n] = rec.tagsize;
            n++;
        }
    }
    out->rendermode = flags;
    for (ch = hdr->channels - 1; ch >= 0; ch--) {
        if (sndgs.sso.set.outputchannels == 2 && hdr->channels == sndgs.sso.set.outputchannels) {
            vals[ch] = 0;
        }
        out->azimuth[ch] = sndgs.srcchancfg3d[hdr->channels - 1][ch] + (unsigned short)vals[ch];
        if ((out->rendermode & 0x14) || out->rendermode == 0) {
            extra->psamples[ch] = (char*)bank + (int)extra->psamples[ch];
        }
        if ((out->rendermode & 0x308) && ref) {
            if (ch == 0) {
                extra->psamples[0] = *ref;
            } else {
                extra->psamples[ch] = *ref + ((int)extra->psamples[ch] - (int)extra->psamples[0]);
            }
        }
    }
}
#endif
