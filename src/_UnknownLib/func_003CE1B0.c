#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE1B0", SNDPLATFORM_packetplay__FiiiiiiP15SNDSAMPLEFORMATP13SNDSAMPLEATTR);
#ifdef SKIP_ASM
// Only what this function uses is declared (see include/snd.h for the PSP names).
typedef struct {
    int Unknown00;
    short Unknown04[6]; // CHANPUB::voices
    char Unknown10[4];
    unsigned int Unknown14; // CHANPUB::frames
    char Unknown18[0xB];
    unsigned char Unknown23; // CHANPUB::numchan
    unsigned short Unknown24; // CHANPUB::rendermode
    char Unknown26[0x66];
} tUnknownSndChan; // 0x8C

typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F; // voicesiopcpu
    unsigned char Unknown30; // voicesspu
    char Unknown31[0x1BF];
    tUnknownSndChan* Unknown1F0;
} tUnknownSndGlobals;

typedef struct {
    unsigned short Unknown00;
    unsigned char Unknown02;
    unsigned char Unknown03; // SNDSAMPLEFORMAT::samplerep
} tUnknownSndFormat;

typedef struct {
    char Unknown00[7];
    unsigned char Unknown07; // SNDSAMPLEATTR::platformver
    char Unknown08[0x10];
    void* Unknown18[6]; // SNDSAMPLEATTR::ptsdata
} tUnknownSndAttr;

extern tUnknownSndGlobals sndgs;

int SNDPLATFORM_setpitch__Fi(int key);
void SNDPLATFORM_set3dpos__Fi(int key);
void SNDPLATFORM_setfxlevel(int key, int level);
int SNDPLATFORM_timemult__Fii(int key, int timemult);
void SNDDRV_setcliplevel(int key, int value);
void SNDPLATFORM_lowpass__Fii(int key, int cutoff);
void SNDPLATFORM_highpass(int key, int value);
void MIX_playinit(int voice, int codec, int a2, int a3, unsigned int a4, void* data, int a6, int a7, int a8, int a9, int a10,
                   int a11, int a12, int index);
void MIX_play(int voice);

// Starts the voices of a packet channel (the channel must be a SPU or IOP one: rendermode bits 4 and not 8); returns 0.
int SNDPLATFORM_packetplay__FiiiiiiP15SNDSAMPLEFORMATP13SNDSAMPLEATTR(int chan, int voice, int timemult, int pad2,
                                                                      int lowpasscutoff, int highpasscutoff,
                                                                      tUnknownSndFormat* format,
                                                                      tUnknownSndAttr* attributes)
{
    tUnknownSndChan* channel = &sndgs.Unknown1F0[voice];
    int i;

    if ((channel->Unknown24 & 8) == 0) {
        if (channel->Unknown24 & 4) {
            for (i = 0; i < channel->Unknown23; i++) {
                MIX_playinit(channel->Unknown04[i] - (sndgs.Unknown30 + sndgs.Unknown2F), format->Unknown03, 0, 0, 0xFFFFFFFF,
                              attributes->Unknown18[i], channel->Unknown23, channel->Unknown14, -1, -1, 0, 0,
                              attributes->Unknown07, i);
            }
            SNDPLATFORM_setpitch__Fi(channel->Unknown04[0]);
            SNDPLATFORM_set3dpos__Fi(channel->Unknown04[0]);
            SNDPLATFORM_setfxlevel(channel->Unknown04[0], 0);
            SNDPLATFORM_timemult__Fii(channel->Unknown04[0], timemult);
            SNDDRV_setcliplevel(channel->Unknown04[0], pad2);
            SNDPLATFORM_lowpass__Fii(channel->Unknown04[0], lowpasscutoff);
            SNDPLATFORM_highpass(channel->Unknown04[0], highpasscutoff);
            for (i = 0; i < channel->Unknown23; i++) {
                MIX_play(channel->Unknown04[i] - (sndgs.Unknown30 + sndgs.Unknown2F));
            }
        }
    }
    return 0;
}
#endif
