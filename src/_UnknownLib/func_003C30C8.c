#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C30C8", SNDDRV_setcliplevel);
#ifdef SKIP_ASM
// The sound system state and one of its channels (SNDGLOBALSTATE and CHANPUB in snd.h, which is C++ only).
typedef struct {
    int Unknown00;
    short Voices[6]; // 0x04
    char Unknown10[0x13];
    unsigned char NumChan; // 0x23: the number of voices
    unsigned short RenderMode;
    char Unknown26[0x66];
} tUnknownChan;

typedef struct {
    char Unknown000[0x2F];
    unsigned char VoicesIopCpu;
    unsigned char VoicesSpu;
    char Unknown031[0x1BF];
    tUnknownChan* Chan; // 0x1F0
} tUnknownSndGlobal;

extern tUnknownSndGlobal sndgs;
void MIX_setclip(int mixerVoice, int amount); // MIX_setClipFilter

// Sets the clip level of a channel's software-mixer voices (SNDDRV_setClipLevel in DevvyDont's decomp; name kept
// func_): only for channels with render bit 4, each voice (as a mixer index) goes to the clip filter, which adds the
// voice's clipping node for a positive amount and removes it for 0 or less.
void SNDDRV_setcliplevel(int channelIndex, int amount)
{
    tUnknownChan* channel;
    int i;
    channel = &sndgs.Chan[channelIndex];
    if (channel->RenderMode & 4) {
        for (i = 0; i < channel->NumChan; i++)
            MIX_setclip(channel->Voices[i] - (sndgs.VoicesSpu + sndgs.VoicesIopCpu), amount);
    }
}
#endif
