#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3658", PATHI_calcwaitbeat);
#ifdef SKIP_ASM
// A node's length entry.
typedef struct {
    int Unknown0;
    unsigned int Unknown4; // the length
} tUnknownPathLength;

// A node record.
typedef struct {
    short Unknown0;        // the length entry, from 1
    unsigned short Unknown2;
    unsigned int Unknown4; // bits 20-23: channels; bits 24-27: a multiplier
    unsigned int Unknown8; // bits 8-9: how to choose; bits 20-31: a node number
} tUnknownPathNode;

typedef struct {
    char Unknown00[0x30];
    int Unknown30;
} tUnknownPathVoice;

// Where a voice is within its node (PATHI_beatinfo fills it in).
typedef struct {
    unsigned int Unknown0_0 : 4;
    unsigned int Unknown0_4 : 28;
    int Unknown04; // the segment length
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18; // the start
} tUnknownPathTiming;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34; // the path data
    short* Unknown38; // the node offsets, in words
    char Unknown3C[0x50 - 0x3C];
    tUnknownPathLength* Unknown50;
} tUnknownPathPlayer;

extern tUnknownPathPlayer* D_0044F420; // the selected slot

int PATHI_beatinfo(tUnknownPathVoice* voice, tUnknownPathTiming* timing);

// 96.65%: same behaviour, see docs/problematic_functions.md.
// Gives the branch value of a node for a voice, by the mode of the node it points at.
int PATHI_calcwaitbeat(tUnknownPathNode* node, tUnknownPathVoice* voice, tUnknownPathTiming* timing)
{
    tUnknownPathNode* target = (tUnknownPathNode*)(D_0044F420->Unknown34 + D_0044F420->Unknown38[node->Unknown8 >> 20] * 4);
    tUnknownPathLength length;
    unsigned int info;
    int segment;
    int result;

    // EA path library (C). The two identical arms below keep retail's unused "done > count" compare.
    if (voice == 0 || voice->Unknown30 == 0) {
        return (target->Unknown8 & 0x300) == 0;
    }
    segment = PATHI_beatinfo(voice, timing);
    length = D_0044F420->Unknown50[node->Unknown0 - 1];
    info = node->Unknown4;
    if ((target->Unknown8 & 0x300) == 0x200) {
        int done = (unsigned int)timing->Unknown18 / (unsigned int)timing->Unknown04;
        int count = ((info >> 20) & 0xF) * ((info >> 24) & 0xF);
        if (done > count) {
            count -= done;
            result = count + 1;
        } else {
            count -= done;
            result = count + 1;
        }
    } else if ((target->Unknown8 & 0x300) == 0x100) {
            int count = timing->Unknown0_0;
            result = (unsigned int)(segment + 1) % count + 1;
            if (result == 0) {
                result = count;
            }
    } else {
            result = (target->Unknown8 & 0x300) == 0x300;
    }
    return result;
}
#endif
