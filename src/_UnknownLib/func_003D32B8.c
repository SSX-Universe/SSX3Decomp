#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D32B8", PATHI_beatinfo);
#ifdef SKIP_ASM
// A node's length entry.
typedef struct {
    int Unknown0;
    unsigned int Unknown4; // the length
} tUnknownPathLength;

// A node record.
typedef struct {
    short Unknown0;          // the length entry, from 1
    unsigned short Unknown2;
    unsigned int Unknown4;   // bits 20-23: channels; bits 24-27: a multiplier
    unsigned int Unknown8;
    unsigned int UnknownC;   // flags
} tUnknownPathNode;

typedef struct {
    char Unknown00[0x20];
    unsigned int Unknown20_0 : 4;
    int Unknown20_4 : 5;       // the channel
    unsigned int Unknown20_9 : 23;
    char Unknown24[0x36 - 0x24];
    short Unknown36;           // the node
    char Unknown38[0x40 - 0x38];
    unsigned int Unknown40;
    char Unknown44[0x54 - 0x44];
    int Unknown54;             // the sound
} tUnknownPathVoice;

// Where a voice is within its node.
typedef struct {
    unsigned int Unknown0_0 : 4;
    unsigned int Unknown0_4 : 4;
    unsigned int Unknown0_8 : 8;  // the segment
    unsigned int Unknown0_16 : 16;
    int Unknown04;                // the segment length
    int Unknown08;                // the length per channel
    unsigned int Unknown0C;       // the total length
    int Unknown10;                // up to the next segment boundary
    int Unknown14;
    int Unknown18;                // the start
} tUnknownPathTiming;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34;                 // the path data
    short* Unknown38;                // the node offsets, in words
    char Unknown3C[0x50 - 0x3C];
    tUnknownPathLength* Unknown50;
} tUnknownPathPlayer;

extern tUnknownPathPlayer* pfstate; // the selected slot

int pathxSND_getposition(int sound, unsigned int* end, unsigned int* start); // the sound's stream positions

// Works out which segment of its node a path voice is in and optionally fills the timing (PATHI_getVoiceSegment in the
// DevvyDont decomp; name kept func_).
int PATHI_beatinfo(tUnknownPathVoice* pathVoice, tUnknownPathTiming* timing)
{
    tUnknownPathNode* nodeRec;
    tUnknownPathLength lenEntry;
    unsigned int end;
    unsigned int start;
    float len;
    float rate;
    float startPos;
    float endPos;
    float x;
    float p;
    float q;
    float toNextSeg;
    int n;

    nodeRec = (tUnknownPathNode*)(pfstate->Unknown34 + pfstate->Unknown38[pathVoice->Unknown36] * 4);
    lenEntry = pfstate->Unknown50[nodeRec->Unknown0 - 1];
    len = lenEntry.Unknown4;
    if (nodeRec->Unknown4 & 0x0F000000) {
        len /= (unsigned int)(((nodeRec->Unknown4 >> 24) & 0xF) * ((nodeRec->Unknown4 >> 20) & 0xF));
    }
    rate = (float)lenEntry.Unknown4 / (float)((nodeRec->Unknown4 >> 20) & 0xF);
    pathxSND_getposition(pathVoice->Unknown54, &end, &start);
    if (pathVoice->Unknown20_4 > 0 && (nodeRec->UnknownC & 2)) {
        startPos = (float)start + (float)pathVoice->Unknown40 * (float)(unsigned int)(((nodeRec->Unknown4 >> 24) & 0xF) * ((nodeRec->Unknown4 >> 20) & 0xF) + (1 - pathVoice->Unknown20_4));
        endPos = (float)lenEntry.Unknown4 - startPos;
    } else {
        startPos = start;
        endPos = end;
    }
    x = endPos / len;
    n = (int)x;
    p = x * len;
    q = rate - p;
    toNextSeg = (float)(n + 1) * len - p;
    if (timing != 0) {
        timing->Unknown0_0 = (nodeRec->Unknown4 >> 24) & 0xF;
        timing->Unknown0_4 = (nodeRec->Unknown8 >> 4) & 0xF;
        timing->Unknown18 = (int)startPos;
        timing->Unknown0C = lenEntry.Unknown4;
        timing->Unknown04 = (int)len;
        timing->Unknown08 = (int)rate;
        timing->Unknown14 = (int)q;
        timing->Unknown10 = (int)toNextSeg;
        timing->Unknown0_8 = n;
    }
    return n;
}
#endif
