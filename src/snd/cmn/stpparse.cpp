#include "common.h"
#include "string.h"
#include "snd.h"

signed char snddefaultenvelope[8] = { -1, -1, -1, 127, 127, 0, 0, 0 };

INCLUDE_ASM("snd/cmn/stpparse", SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Unpacks the next timbre's tags into patch; returns whether another one follows.
int SNDI_parsetimbre(void** pptp, SNDIPATCHHEADER* pph)
{
    int val[43];    // the values of the common tags
    void* ptr[43];  // and where their data is
    int platval[46];   // the same for the platform tags, from 0x80
    void* platptr[46];
    int azimuth[6];
    SNDTAGINFO info;
    int i;

    memset(azimuth, 0, sizeof(azimuth));
    pph->ptimbre = info.ptag = static_cast<unsigned char*>(*pptp);
    for (i = 0; i < 43; i++) {
        ptr[i] = 0;
    }
    for (i = 0; i < 46; i++) {
        platptr[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        pph->ptimestretchdata[i] = 0;
        pph->timestretchsize[i] = 0;
    }
    int more = 0;
    val[1] = 0;
    val[2] = 127;
    val[3] = 0;
    val[4] = 127;
    val[6] = 0;
    val[7] = 60;
    val[8] = -1;
    val[9] = 1;
    val[10] = 0;
    val[12] = 64;
    val[13] = 0;
    val[14] = 127;
    val[15] = 0;
    val[16] = 0;
    val[17] = 0;
    val[18] = 0;
    val[19] = 0;
    pph->numuserdata = 0;
    val[23] = 0;
    val[25] = reinterpret_cast<int>(snddefaultenvelope);
    val[26] = 0;
    val[28] = 127;
    val[38] = 0;
    val[39] = 0;
    val[40] = 0;
    val[41] = 0;
    val[42] = 0;
    val[29] = 0;
    val[30] = 0;
    val[31] = 0;
    val[32] = 0;
    val[33] = 0;
    val[34] = 0;
    val[35] = 0;
    val[36] = 0;
    val[37] = 1;
    platval[2] = 1;
    platval[0] = 0;
    platval[4] = 22050;
    platval[5] = 0;
    platval[6] = -1;
    platval[7] = -1;
    platval[32] = 5;
    platval[12] = 8;
    platval[8] = 0;
    platval[28] = 0;
    platval[9] = 0;
    platval[29] = 0;
    platval[20] = 0;
    platval[30] = 0;
    platval[21] = 0;
    platval[31] = 0;
    platval[34] = 0;
    platval[38] = 0;
    platval[35] = 0;
    platval[39] = 0;

    while (SNDI_gettag(&info)) {
        if (info.tagtype < 43) {
            val[info.tagtype] = info.tagval;
            ptr[info.tagtype] = info.tagptr;
            if (info.tagtype == 20) {
                pph->puserdata[pph->numuserdata] = info.tagptr;
                pph->userdatasize[pph->numuserdata] = info.tagsize;
                pph->numuserdata++;
            }
        } else if (static_cast<unsigned int>(info.tagtype - 0x80) < 46) {
            platval[info.tagtype - 0x80] = info.tagval;
            platptr[info.tagtype - 0x80] = info.tagptr;
            if (info.tagtype == 0x98) {
                pph->ptimestretchdata[0] = info.tagptr;
                pph->timestretchsize[0] = info.tagsize;
            } else if (info.tagtype == 0x99) {
                pph->ptimestretchdata[1] = info.tagptr;
                pph->timestretchsize[1] = info.tagsize;
            } else if (info.tagtype == 0x9A) {
                pph->ptimestretchdata[2] = info.tagptr;
                pph->timestretchsize[2] = info.tagsize;
            } else if (info.tagtype == 0x9B) {
                pph->ptimestretchdata[3] = info.tagptr;
                pph->timestretchsize[3] = info.tagsize;
            } else if (info.tagtype == 0xA4) {
                pph->ptimestretchdata[4] = info.tagptr;
                pph->timestretchsize[4] = info.tagsize;
            } else if (info.tagtype == 0xA5) {
                pph->ptimestretchdata[5] = info.tagptr;
                pph->timestretchsize[5] = info.tagsize;
            }
        } else if (info.tagtype == 0xFE) {
            more = 1;
            break;
        }
    }

    pph->velmin = val[1];
    pph->velmax = val[2];
    pph->keymin = val[3];
    pph->keymax = val[4];
    pph->priority = val[6];
    pph->basekey = val[7];
    pph->releaseenvelope = val[8];
    pph->numenvelopes = val[9];
    pph->bendrange = val[10];
    pph->pan = val[12];
    pph->randpan = val[13];
    pph->vol = val[14];
    pph->randvol = val[15];
    pph->detune = val[16];
    pph->randdetune = val[17];
    pph->pvoltable = static_cast<signed char*>(ptr[18]) + val[18];
    pph->fxlevel0 = val[19];
    pph->pbendtable = static_cast<signed char*>(ptr[23]) + val[23];
    pph->penvelope = reinterpret_cast<ENVELOPE*>(static_cast<char*>(ptr[25]) + val[25]);
    pph->loopoffset[0] = val[26];
    pph->loopoffset[1] = val[38];
    pph->loopoffset[2] = val[39];
    pph->loopoffset[3] = val[40];
    pph->loopoffset[4] = val[41];
    pph->loopoffset[5] = val[42];
    pph->initialenvvol = val[28];
    pph->plfovol = static_cast<signed char*>(ptr[29]) + val[29];
    pph->lfovollength = val[30];
    pph->lfovolrand = val[31];
    pph->plfopitch = static_cast<signed char*>(ptr[32]) + val[32];
    pph->lfopitchlength = val[33];
    pph->lfopitchdepth = val[34];
    pph->lfopitchrand = val[35];
    pph->masterranddetune = val[36];
    pph->panmult = val[37];
    pph->platformver = platval[0];
    pph->numchan = platval[2];
    pph->samplerep = platval[32];
    pph->samplerate = platval[4];
    pph->totalframes = platval[5];
    pph->sustainstart = platval[6];
    pph->sustainend = platval[7];
    pph->rendermode = platval[12];
    pph->paudioramaddr = static_cast<int*>(platptr[10]);
    pph->sampleoffset[0] = platval[8];
    azimuth[0] = platval[28];
    pph->sampleoffset[1] = platval[9];
    azimuth[1] = platval[29];
    pph->sampleoffset[2] = platval[20];
    azimuth[2] = platval[30];
    pph->sampleoffset[3] = platval[21];
    azimuth[3] = platval[31];
    pph->sampleoffset[4] = platval[34];
    azimuth[4] = platval[38];
    pph->sampleoffset[5] = platval[35];
    azimuth[5] = platval[39];

    for (i = 0; i < pph->numchan; i++) {
        if (sndgs.sso.set.outputchannels == 2 && pph->numchan == 2) {
            azimuth[i] = 0;
        }
        pph->azimuth[i] = sndgs.srcchancfg3d[pph->numchan - 1][i] + azimuth[i];
    }
    *pptp = info.ptag;
    return more;
}
#endif
