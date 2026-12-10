#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8158", func_003C8158);
#ifdef SKIP_ASM
// What a decoder's init function receives.
typedef struct {
    int Unknown00;  // the sample data
    int Unknown04;  // the loop start data
    int Unknown08;  // the channel count
    int Unknown0C;  // the total frames
    int Unknown10;  // the sustain start
    int Unknown14;  // the sustain end
    int Unknown18;  // 16 bits
    int Unknown1C;  // the voice
    int Unknown20;  // the CPU byte
    int Unknown24;  // the platform version
    int Unknown28;  // out: the get-frame function
} tUnknownUnpackInit;

// The start of a filter chain node.
typedef struct {
    int Unknown00;
    int Unknown04;
    char Unknown08[0x10];
    short Unknown18;        // the order in the chain
    signed char Unknown1A;  // the priority
} tUnknownFilter;

// A mixer voice (0x60 bytes).
typedef struct {
    char Unknown00;               // the state
    char Unknown01[0x3F];
    tUnknownFilter* Unknown40;    // the head of the filter chain
    int Unknown44;                // the get-frame function
    tUnknownFilter* Unknown48;    // the decoder
    tUnknownFilter* Unknown4C;    // the time stretcher
    int Unknown50;
    int Unknown54;
    int Unknown58;
    int Unknown5C;
} tUnknownMixVoice;

typedef struct {
    char Unknown00[0x18];
    void (*Unknown18[6][3])(tUnknownFilter*, tUnknownUnpackInit*); // the decoder inits, by format and play type
    int Unknown60[6][3];                                           // their state sizes
    char UnknownA8[0x1DC - 0xA8];
    tUnknownMixVoice* Unknown1DC;
} tUnknownMixer;

extern tUnknownMixer D_00515B40;
extern unsigned char D_0050AA62;

void* SNDMEMI_allocz__Fi(int size);
void func_003C8F48(tUnknownFilter** head, tUnknownFilter* node); // links a node into the chain
void func_003CB280(tUnknownFilter* node, int data, int voice);   // sets up the time stretcher

// Sets up a mixer voice for playback (MIX_playinit in DevvyDont's decomp; name kept func_): clears the voice's
// state, picks the decoder from the sample format (8, 10, 4, 22, 16, 23) and the play type, allocates and
// initialises it and links it into the filter chain; time-stretch data adds a stretcher node.
void func_003C8158(int id, int format, int type, int sampleData, int loopStart, int stretch, int channels,
                   int totalFrames, int sustainStart, int sustainEnd, int unused10, int unused11, int platformVersion,
                   int priority)
{
    tUnknownUnpackInit init;
    tUnknownMixVoice* voice;
    int n, k;

    voice = &D_00515B40.Unknown1DC[id];
    voice->Unknown40 = 0;
    voice->Unknown48 = 0;
    voice->Unknown50 = 0;
    voice->Unknown58 = 0;
    voice->Unknown5C = 0;
    voice->Unknown4C = 0;
    init.Unknown18 = 1;
    init.Unknown28 = 0;
    n = -1;
    if (format == 8) {
        n = 0;
    } else if (format == 10) {
        n = 1;
    } else if (format == 4) {
        n = 2;
    } else if (format == 22) {
        n = 3;
    } else if (format == 16) {
        n = 4;
    } else if (format == 23) {
        n = 5;
    }
    if (type == 1) {
        k = 0;
        if (sustainEnd >= 1) {
            k = 1;
        }
    } else {
        k = 2;
        if (type != 0) {
            k = 0;
        }
    }
    if (D_00515B40.Unknown18[n][k] != 0) {
        voice->Unknown48 = SNDMEMI_allocz__Fi(D_00515B40.Unknown60[n][k]);
        init.Unknown00 = sampleData;
        init.Unknown04 = loopStart;
        init.Unknown08 = channels;
        init.Unknown24 = platformVersion;
        init.Unknown0C = totalFrames;
        init.Unknown10 = sustainStart;
        init.Unknown14 = sustainEnd;
        init.Unknown20 = D_0050AA62;
        init.Unknown1C = id;
        voice->Unknown48->Unknown04 = 0;
        voice->Unknown48->Unknown18 = 0xF0;
        voice->Unknown48->Unknown1A = priority;
        D_00515B40.Unknown18[n][k](voice->Unknown48, &init);
        voice->Unknown44 = init.Unknown28;
        func_003C8F48(&voice->Unknown40, voice->Unknown48);
    }
    if (stretch != 0) {
        if (type != 0) {
            id = -1;
        }
        voice->Unknown4C = SNDMEMI_allocz__Fi(6184);
        voice->Unknown4C->Unknown04 = 0;
        voice->Unknown4C->Unknown18 = 200;
        voice->Unknown4C->Unknown1A = priority;
        func_003CB280(voice->Unknown4C, stretch, id);
        func_003C8F48(&voice->Unknown40, voice->Unknown4C);
    }
    voice->Unknown00 = 1;
}
#endif
