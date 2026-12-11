#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BBDA0", SNDI_parsepatchtags);
#ifdef SKIP_ASM
/* The sound library structures this uses (snd.h is C++ only; see it for the layouts). */
typedef struct {
    unsigned short samplerate;
    unsigned char channels;
    unsigned char samplerep;
} tFormat;
typedef struct {
    short detune;
    signed char priority;
    signed char vol;
    signed char pan;
    signed char fxlevel0;
    signed char bendrange;
    unsigned char platformver;
    unsigned short rendermode;
    char padchar[2];
    unsigned short azimuth[6];
    void* ptsdata[6];
    int tsdatasize[6];
    void* puserdata[4];
    int userdatasize[4];
} tAttr;
typedef struct {
    unsigned int totalframes;
    void* psamples[6];
} tDesc;
typedef struct {
    unsigned char* ptag;
    int tagtype;
    int tagval;
    void* tagptr;
    unsigned int tagsize;
} tTag;
extern unsigned short D_0050ABC8[][6]; /* the channel angles for each channel count */

void* memset(void* dest, int value, int size);
int SNDI_initsampleattr(tAttr* attributes); /* attribute defaults */
int SNDI_gettag__FP10SNDTAGINFO(tTag* tag);

/* Reads a generic ("GSTR") patch's sample format, attributes and description (SNDI_patchtohdrgen in the DevvyDont
   decomp; name kept func_). The common tag values and platform tag pointers are collected but not used. */
void SNDI_parsepatchtags(int unused, unsigned char* src, tFormat* hdr, tAttr* out, tDesc* extra)
{
    int commonVals[43];
    void* commonPtrs[43];
    int platformVals[46];
    void* platformPtrs[46];
    tTag rec;
    int i;
    int k;

    k = 0;
    memset(hdr, 0, 4);
    memset(out, 0, 104);
    memset(extra, 0, 0x1C);
    SNDI_initsampleattr(out);
    rec.ptag = src + 8;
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
    while (SNDI_gettag__FP10SNDTAGINFO(&rec) != 0) {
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
        out->azimuth[i] = D_0050ABC8[hdr->channels - 1][i];
    }
}
#endif
