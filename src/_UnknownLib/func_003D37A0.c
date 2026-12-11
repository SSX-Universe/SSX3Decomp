#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D37A0", PATHI_nextnode);
#ifdef SKIP_ASM
// A voice of the selected path player; only what this function uses is declared.
typedef struct {
    char Unknown00[0x20];
    int Repeat : 4; // 0x20: the remaining repeat count
    int Unknown20Rest : 28;
    char Unknown24[8];
    short Unknown2C; // the node being repeated, -1 when none
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x34];
    unsigned int* Unknown34; // the node records
    short* Unknown38;        // the node index by node number
    char Unknown3C[0x1C];
    tUnknownPathVoice* Unknown58[1]; // the voices
} tUnknown0044F420;

typedef struct {
    signed char Lo; // the selector range
    signed char Hi;
    short Target;
} tUnknownBranch;

extern tUnknown0044F420* D_0044F420[];

// Picks the node that follows path node `node` for a selector value from the node's branch table (PATHI_pickBranch
// in DevvyDont's decomp; name kept func_): the first branch whose range holds the selector wins, else the branch with
// the nearest range edge; -1 when the node has no branches. A voice repeating this node uses its remaining repeat count
// as the selector and counts it down.
int PATHI_nextnode(int node, int selector)
{
    tUnknown0044F420* pathPlayer = D_0044F420[0];
    int nextNode = -1;
    unsigned int* nodeRec = pathPlayer->Unknown34 + pathPlayer->Unknown38[node];
    unsigned int w0 = nodeRec[0];
    tUnknownPathVoice* pathVoice = pathPlayer->Unknown58[(w0 >> 16) & 0x1F];
    tUnknownBranch* branch = (tUnknownBranch*)(nodeRec + 4);
    unsigned int i;
    if (pathVoice->Unknown2C == node) {
        selector = pathVoice->Repeat & 0x7F;
        if ((int)w0 >> 28 > 0) {
            if (--pathVoice->Repeat == -1) {
                pathVoice->Unknown2C = -1;
            }
        }
    }
    for (i = 0; i < ((nodeRec[1] >> 12) & 0x1F); i++) {
        if (selector >= branch[i].Lo && branch[i].Hi >= selector) {
            nextNode = branch[i].Target;
            break;
        }
    }
    if (nextNode < 0) {
        int n = (nodeRec[1] >> 12) & 0x1F;
        if (n <= 0) {
            nextNode = -1;
        } else {
            tUnknownBranch* best = branch;
            int bd = 0x7F;
            int k;
            for (k = 0; k < n; k++) {
                int loDist = branch[k].Lo - selector;
                int hiDist = branch[k].Hi - selector;
                int nearDist;
                if (loDist < 0)
                    loDist = -loDist;
                if (hiDist < 0)
                    hiDist = -hiDist;
                nearDist = loDist < hiDist ? loDist : hiDist;
                if (nearDist < bd) {
                    bd = nearDist;
                    best = &branch[k];
                }
            }
            nextNode = (unsigned short)best->Target;
        }
    }
    return nextNode;
}
#endif
