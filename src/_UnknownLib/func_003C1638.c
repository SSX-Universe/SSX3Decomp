#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003C1638", SNDDRV_initpacketbuffer);
#ifdef SKIP_ASM
// The parts of the sound platform state at SndDrvPs2 this uses (see tUnknownSndPlatformState in snd.h).
typedef struct {
    char Unknown000[0xCB0];
    char* voiceTable;            // 0x0CB0
    int* header;                 // 0x0CB4
    char* Unknown0CB8;
    char Unknown0CBC[0x1AB2 - 0xCBC];
    unsigned short used;         // 0x1AB2: bytes of the command buffer in use
    char* buffer;                // 0x1AB4: the command buffer, uncached
    int Unknown1AB8;
    char* output[14];            // 0x1ABC: a mix buffer per output channel
    char* Unknown1AF4;
    char Unknown1AF8[8];
    char* Unknown1B00;           // the command buffer, cached
    int Unknown1B04;
    int Unknown1B08;             // its length
    int Unknown1B0C;
} tUnknownSndCommandState;

// The parts of sndgs this uses (the PSP's sso.set).
typedef struct {
    char Unknown00[0x2A];
    unsigned short outputrate;
    char Unknown2C[0x42 - 0x2C];
    unsigned char routemaincpufxtoiopcpu;
    char Unknown43[0x47 - 0x43];
    unsigned char outputchannels;
    unsigned char outputlfe;
    unsigned char outputspdifmode;
} tUnknownSndSettings;

extern tUnknownSndCommandState SndDrvPs2;
extern tUnknownSndSettings sndgs;
extern char snddrvcmdbuffer[]; // the command buffer

void MIX_setfxdest(char* buffer); // sets where the effect send is written

// 98.76%: same behaviour, see docs/problematic_functions.md. EA sound library (C).
// Lays out the buffer of tagged blocks the sound thread sends the IOP each frame.
void SNDDRV_initpacketbuffer(void)
{
    int samples;
    int length;
    int* size;
    unsigned short* pcmSize;
    int channels;
    int i;

    SndDrvPs2.buffer = (char*)((int)snddrvcmdbuffer | 0x20000000);
    memset(SndDrvPs2.buffer, 0, 0x2C00);
    length = samples = (sndgs.outputrate << 9) / 48000;
    SndDrvPs2.used = 0;
    *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 0;
    SndDrvPs2.used += 4;
    SndDrvPs2.header = (int*)(SndDrvPs2.buffer + SndDrvPs2.used);
    SndDrvPs2.used += 0xC;
    *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 3;
    SndDrvPs2.used += 4;
    size = (int*)(SndDrvPs2.buffer + SndDrvPs2.used);
    SndDrvPs2.used += 4;
    SndDrvPs2.voiceTable = SndDrvPs2.buffer + SndDrvPs2.used;
    *size = 0x2A0;
    SndDrvPs2.used += 0x2A0;
    while (SndDrvPs2.used & 0xF) {
        SndDrvPs2.used++;
        (*size)++;
    }
    if (sndgs.routemaincpufxtoiopcpu) {
        *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 2;
        SndDrvPs2.used += 0x10;
        MIX_setfxdest(SndDrvPs2.buffer + SndDrvPs2.used);
        SndDrvPs2.used += samples * 4;
    }
    *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 1;
    SndDrvPs2.used += 4;
    pcmSize = (unsigned short*)(SndDrvPs2.buffer + SndDrvPs2.used);
    SndDrvPs2.used += 0xC;
    channels = sndgs.outputchannels + sndgs.outputlfe;
    for (i = 0; i < channels; i++) {
        SndDrvPs2.output[i] = SndDrvPs2.buffer + (SndDrvPs2.used + i * length * 2);
    }
    *pcmSize = length * ((sndgs.outputchannels + sndgs.outputlfe) << 1);
    if (sndgs.outputchannels == 1) {
        SndDrvPs2.output[1] = SndDrvPs2.buffer + (SndDrvPs2.used + samples * 2);
        *pcmSize += samples * 2;
    }
    SndDrvPs2.used += *pcmSize;
    if (sndgs.outputspdifmode & 2) {
        *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 4;
        SndDrvPs2.used += 4;
        SndDrvPs2.used += 0xC;
        SndDrvPs2.Unknown1AF4 = SndDrvPs2.buffer + SndDrvPs2.used;
        SndDrvPs2.used += 0x800;
    }
    *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 5;
    SndDrvPs2.used += 4;
    SndDrvPs2.Unknown0CB8 = SndDrvPs2.buffer + SndDrvPs2.used;
    SndDrvPs2.used += 0xC;
    *(int*)(SndDrvPs2.buffer + SndDrvPs2.used) = 6;
    SndDrvPs2.used += 0x10;
    SndDrvPs2.header[1] = SndDrvPs2.used;
    SndDrvPs2.Unknown1B00 = snddrvcmdbuffer;
    SndDrvPs2.Unknown1B0C = 0;
    SndDrvPs2.Unknown1B08 = SndDrvPs2.used;
}
#endif
