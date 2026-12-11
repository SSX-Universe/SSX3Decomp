#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C2EC8", SNDPLATFORM_setdrylevel);
#ifdef SKIP_ASM
// The IOP voice block the dry mask lives in; only what this function uses is declared.
typedef struct {
    char Unknown00[8];
    long Unknown08; // one bit per voice: dry (on) or not
} tUnknownVoiceMask;

// The sound system state and one of its channels (SNDGLOBALSTATE and CHANPUB in snd.h, which is C++ only).
typedef struct {
    int Unknown00;
    short Unknown04[6];
    char Unknown10[0x13];
    unsigned char NumChan; // 0x23: the number of voices
    unsigned short RenderMode;
    char Unknown26[0x39];
    signed char DryLevel; // 0x5F
    char Unknown60[0x2C];
} tUnknownChan;

typedef struct {
    char Unknown000[0x49];
    unsigned char OutputSpdifMode;
    char Unknown04A[0x1A6];
    tUnknownChan* Chan; // 0x1F0
} tUnknownSndGlobal;

extern tUnknownSndGlobal sndgs;

typedef struct {
    char Unknown0000[0xCB0];
    tUnknownVoiceMask* Unknown0CB0;
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;
void SNDPLATFORM_setvol__Fi(int chan);

// Applies a channel's dry level to its voices (SNDDRV_applyDryLevel in DevvyDont's decomp; name kept func_): for a
// rendermode with bit 8 it sets or clears each voice's bit in the mask (and the DTS twin 0x18 higher) by whether the
// dry level is non-zero; the other modes fold the dry level into the volume, so they recompute it.
void SNDPLATFORM_setdrylevel(int idx)
{
    tUnknownChan* channel = &sndgs.Chan[idx];
    int i;
    if (channel->RenderMode & 8) {
        for (i = 0; i < channel->NumChan; i++) {
            if (channel->DryLevel)
                SndDrvPs2.Unknown0CB0->Unknown08 |= (long)1 << channel->Unknown04[i];
            else
                SndDrvPs2.Unknown0CB0->Unknown08 &= ~((long)1 << channel->Unknown04[i]);
            if (sndgs.OutputSpdifMode == 2) {
                if (channel->DryLevel)
                    SndDrvPs2.Unknown0CB0->Unknown08 |= (long)1 << (channel->Unknown04[i] + 0x18);
                else
                    SndDrvPs2.Unknown0CB0->Unknown08 &= ~((long)1 << (channel->Unknown04[i] + 0x18));
            }
        }
    } else if (channel->RenderMode & 0x100) {
        SNDPLATFORM_setvol__Fi(idx);
    } else {
        SNDPLATFORM_setvol__Fi(idx);
    }
}
#endif
