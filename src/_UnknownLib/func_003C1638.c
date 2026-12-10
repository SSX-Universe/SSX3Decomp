#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003C1638", func_003C1638);
#ifdef SKIP_ASM
// The parts of the sound platform state at D_0050AD00 this uses (see tUnknownSndPlatformState in snd.h).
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

extern tUnknownSndCommandState D_0050AD00;
extern tUnknownSndSettings sndgs;
extern char D_00512B80[]; // the command buffer

void func_003CBC00(char* buffer); // sets where the effect send is written

// 98.76%: same behaviour, see docs/problematic_functions.md. EA sound library (C).
// Lays out the buffer of tagged blocks the sound thread sends the IOP each frame.
void func_003C1638(void)
{
    int samples;
    int length;
    int* size;
    unsigned short* pcmSize;
    int channels;
    int i;

    D_0050AD00.buffer = (char*)((int)D_00512B80 | 0x20000000);
    memset(D_0050AD00.buffer, 0, 0x2C00);
    length = samples = (sndgs.outputrate << 9) / 48000;
    D_0050AD00.used = 0;
    *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 0;
    D_0050AD00.used += 4;
    D_0050AD00.header = (int*)(D_0050AD00.buffer + D_0050AD00.used);
    D_0050AD00.used += 0xC;
    *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 3;
    D_0050AD00.used += 4;
    size = (int*)(D_0050AD00.buffer + D_0050AD00.used);
    D_0050AD00.used += 4;
    D_0050AD00.voiceTable = D_0050AD00.buffer + D_0050AD00.used;
    *size = 0x2A0;
    D_0050AD00.used += 0x2A0;
    while (D_0050AD00.used & 0xF) {
        D_0050AD00.used++;
        (*size)++;
    }
    if (sndgs.routemaincpufxtoiopcpu) {
        *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 2;
        D_0050AD00.used += 0x10;
        func_003CBC00(D_0050AD00.buffer + D_0050AD00.used);
        D_0050AD00.used += samples * 4;
    }
    *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 1;
    D_0050AD00.used += 4;
    pcmSize = (unsigned short*)(D_0050AD00.buffer + D_0050AD00.used);
    D_0050AD00.used += 0xC;
    channels = sndgs.outputchannels + sndgs.outputlfe;
    for (i = 0; i < channels; i++) {
        D_0050AD00.output[i] = D_0050AD00.buffer + (D_0050AD00.used + i * length * 2);
    }
    *pcmSize = length * ((sndgs.outputchannels + sndgs.outputlfe) << 1);
    if (sndgs.outputchannels == 1) {
        D_0050AD00.output[1] = D_0050AD00.buffer + (D_0050AD00.used + samples * 2);
        *pcmSize += samples * 2;
    }
    D_0050AD00.used += *pcmSize;
    if (sndgs.outputspdifmode & 2) {
        *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 4;
        D_0050AD00.used += 4;
        D_0050AD00.used += 0xC;
        D_0050AD00.Unknown1AF4 = D_0050AD00.buffer + D_0050AD00.used;
        D_0050AD00.used += 0x800;
    }
    *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 5;
    D_0050AD00.used += 4;
    D_0050AD00.Unknown0CB8 = D_0050AD00.buffer + D_0050AD00.used;
    D_0050AD00.used += 0xC;
    *(int*)(D_0050AD00.buffer + D_0050AD00.used) = 6;
    D_0050AD00.used += 0x10;
    D_0050AD00.header[1] = D_0050AD00.used;
    D_0050AD00.Unknown1B00 = D_00512B80;
    D_0050AD00.Unknown1B0C = 0;
    D_0050AD00.Unknown1B08 = D_0050AD00.used;
}
#endif
