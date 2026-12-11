#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3D20", PATHI_seeknextnode);
#ifdef SKIP_ASM
// A path voice (0x110 bytes).
typedef struct {
    char Unknown00;
    unsigned char Unknown01;      // the selector
    char Unknown02[0x20 - 2];
    unsigned int Unknown20_0 : 4;
    int Unknown20_4 : 5;          // the channel
    unsigned int Unknown20_9 : 23;
    char Unknown24[0x2F - 0x24];
    unsigned char Unknown2F;
    char Unknown30[6];
    short Unknown36;              // the node
    char Unknown38[0x110 - 0x38];
} tUnknownPathVoice;

typedef struct {
    unsigned short Unknown0;
    unsigned short Unknown2; // the low 5 bits name the voice
    unsigned int Unknown4;   // bits 20-23: channels; bits 24-27: a multiplier
    int Unknown8;
    int UnknownC;            // flags
} tUnknownPathNode;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34;                 // the path data
    short* Unknown38;                // the node offsets, in words
    char Unknown3C[0x58 - 0x3C];
    tUnknownPathVoice* Unknown58[32];
    char UnknownD8[0x91C - 0xD8];
    int Unknown91C;                  // the pending events
} tUnknownPathPlayer;

extern tUnknownPathPlayer* D_0044F420; // the selected slot

int PATHI_nextnode(int node, int selector);          // picks a branch
int PATHI_enternode(int id, int start, int selector); // follows the control nodes
void PATHI_nodeevent(int node);                       // posts the hand-over
int PATHI_queuenode(tUnknownPathVoice* voice);        // queues the voice's node

// Moves a path voice on to its next node and queues it, or hands the path to another voice (PATHI_advanceVoice in the
// DevvyDont decomp; name kept func_). The voice and the event count are restored when queueing fails.
void PATHI_seeknextnode(int idx)
{
    tUnknownPathVoice save;
    tUnknownPathVoice* pathVoice;
    tUnknownPathVoice* w;
    tUnknownPathNode* nodeRec;
    int old;
    int ch;
    int sel;
    int n;
    int k;
    int queueResult;

    sel = -1;
    old = D_0044F420->Unknown91C;
    pathVoice = D_0044F420->Unknown58[idx];
    save = *pathVoice;
    ch = -1;
    k = pathVoice->Unknown36;
    nodeRec = (tUnknownPathNode*)(D_0044F420->Unknown34 + D_0044F420->Unknown38[k] * 4);
    n = pathVoice->Unknown20_4;
    if (pathVoice->Unknown2F) {
        ch = 1;
    }
    if (n > 0 && (nodeRec->UnknownC & 2) && (int)(((nodeRec->Unknown4 >> 24) & 0xF) * ((nodeRec->Unknown4 >> 20) & 0xF)) >= n) {
        sel = k;
        ch = n;
    } else if (pathVoice->Unknown36 >= 0) {
        sel = PATHI_nextnode(pathVoice->Unknown36, pathVoice->Unknown01);
    }
    if (sel >= 0) {
        sel = PATHI_enternode(pathVoice->Unknown36, sel, pathVoice->Unknown01);
    }
    nodeRec = (tUnknownPathNode*)(D_0044F420->Unknown34 + D_0044F420->Unknown38[sel] * 4);
    w = D_0044F420->Unknown58[nodeRec->Unknown2 & 0x1F];
    if (w != 0 && w != pathVoice) {
        pathVoice->Unknown36 = -1;
        pathVoice->Unknown20_4 = ch;
        PATHI_nodeevent(sel);
        return;
    }
    pathVoice->Unknown36 = sel;
    pathVoice->Unknown20_4 = ch;
    queueResult = PATHI_queuenode(pathVoice);
    if (queueResult >= 0 || queueResult == -9999) {
        return;
    }
    D_0044F420->Unknown91C = old;
    *pathVoice = save;
}
#endif
