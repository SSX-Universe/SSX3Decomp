#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3250", SNDPLATFORM_highpass);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    short Unknown04[0xF]; // the voices the channel uses
    char Unknown22;
    unsigned char Unknown23; // how many
    unsigned short Unknown24; // the render kinds
    char Unknown26[0x66];
} tUnknown0050A8E8Entry;

typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F;
    unsigned char Unknown30;
    char Unknown31[0x1BF];
    tUnknown0050A8E8Entry* Unknown1F0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 sndgs;

void MIX_sethighpass(int voice, int cutoff); // sets a software-mixer voice's high-pass filter

// Sets the high-pass cutoff of a channel's software-mixer voices (SNDPLATFORM_highpass in DevvyDont's decomp; name
// kept func_). Only render kind 4 channels are affected.
void SNDPLATFORM_highpass(int channelIndex, int cutoff)
{
    tUnknown0050A8E8Entry* channel;
    int i;
    channel = &sndgs.Unknown1F0[channelIndex];
    if (channel->Unknown24 & 4) {
        for (i = 0; i < channel->Unknown23; i++) {
            MIX_sethighpass(channel->Unknown04[i] - (sndgs.Unknown30 + sndgs.Unknown2F), cutoff);
        }
    }
}
#endif
