#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9C08", SFILTER_unpackpf);
#ifdef SKIP_ASM
// Only what this function uses is declared (the C++ callees by their compiler names).
typedef struct {
    char Unknown00[0x1C];
    short* Unknown1C;         // the current packet
    int Unknown20;            // its frames
    int Unknown24;            // the position in it
    int Unknown28;            // the packet player handle
    int Unknown2C;            // frames played since the last report
    unsigned char Unknown30;  // set when the packets hold 16-bit samples
    unsigned char Unknown31;  // the player's channel
} tUnknownUnpackState;

void SNDPKTPLAYI_freeframes__Fiii(int player, int channel, int frames);
void* SNDPKTPLAYI_get__FiiPiT2(int player, int channel, int* frames, int* last);
void MIXI_convert16tofloat(int count, short* source, int* output);
void* memset(void* dest, int value, unsigned int size);

// Filter process function: converts 16-bit PCM from a packet player to floats (devvy SFILTER_unpackpf; name kept
// func_). First reports the frames played since the last call, then fills the output a packet at a time. Without a
// packet the rest is zero-filled once anything played. Returns the frames produced since the report.
int SFILTER_unpackpf(tUnknownUnpackState* node, int frames, int unused, int* output)
{
    int blockLength;
    int last;
    int run;
    if (node->Unknown2C != 0) {
        SNDPKTPLAYI_freeframes__Fiii(node->Unknown28, node->Unknown31, node->Unknown2C);
        node->Unknown2C = 0;
    }
    while (frames > 0) {
        if (node->Unknown24 >= node->Unknown20) {
            node->Unknown1C = SNDPKTPLAYI_get__FiiPiT2(node->Unknown28, node->Unknown31, &blockLength, &last);
            if (node->Unknown1C == 0) {
                if (node->Unknown2C != 0) {
                    memset(output, 0, frames * 4);
                }
                return node->Unknown2C;
            }
            node->Unknown24 = 0;
            node->Unknown20 = blockLength;
        }
        run = node->Unknown20 - node->Unknown24;
        if (frames < run) {
            run = frames;
        }
        if (node->Unknown30 != 0) {
            MIXI_convert16tofloat(run, node->Unknown1C + node->Unknown24, output);
        }
        output += run;
        frames -= run;
        node->Unknown24 += run;
        node->Unknown2C += run;
    }
    return node->Unknown2C;
}
#endif
