#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3900", PATHI_enternode);
#ifdef SKIP_ASM
// A node record.
typedef struct {
    short Unknown0;          // the type: 0 or less for control nodes
    unsigned short Unknown2; // the low 5 bits name the voice
    unsigned int Unknown4;
    unsigned int Unknown8;
    unsigned int UnknownC;
} tUnknownPathNode;

typedef struct {
    char Unknown00[0x20];
    unsigned int Unknown20_0 : 4; // the repeat count
    int Unknown20_4 : 5;
    unsigned int Unknown20_9 : 23;
    char Unknown24[0x2C - 0x24];
    short Unknown2C;              // the repeating node
    char Unknown2E[2];
    tUnknownPathNode* Unknown30;  // the current record
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    char* Unknown34;                 // the path data
    short* Unknown38;                // the node offsets, in words
    char Unknown3C[4];
    short* Unknown40;                // the event offsets, in words
    char Unknown44[0x54 - 0x44];
    unsigned int* Unknown54;         // the cues
    tUnknownPathVoice* Unknown58[32];
    char UnknownD8[0x928 - 0xD8];
} tUnknownPathPlayer;

// A timed event item.
typedef struct {
    int Unknown00;
    int Unknown04;            // the time
    signed char Unknown08;
    unsigned char Unknown09;  // the type
    short Unknown0A;
    unsigned char Unknown0C;
    unsigned long Unknown0D_0 : 7; // the cue
    unsigned long Unknown0D_7 : 1;
    unsigned short Unknown0E; // the delay
} tUnknownItem;

// The event header the item is appended to.
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    unsigned long Unknown0C_0 : 12;
    unsigned long Unknown0C_12 : 4;
    unsigned long Unknown0C_16 : 6;
    unsigned long Unknown0C_22 : 10;
} tUnknownQueue;

extern tUnknownPathPlayer* D_0044F420;       // the selected slot
extern void (*D_0044F424)(int id, int node); // the node change callback
extern int D_0044F430;                       // the selected id
extern unsigned int D_0044F438;              // the tick
extern tUnknownPathPlayer D_00517610[];

int PATHI_routenode(int index, int value);  // remaps a node
int PATHI_nextnode(int node, int selector); // picks a branch
void* memset(void* dest, int value, int size);
void PATHI_addaction(tUnknownQueue* queue, const tUnknownItem* item);
void* PATHI_copyevent(tUnknownQueue* event); // copies an event
int PATHI_addevent(unsigned int handle, void* event); // queues it

// Follows a path from a node through its control nodes until a playable node and returns it (PATHI_followPath in the
// DevvyDont decomp; name kept func_).
int PATHI_enternode(int id, int start, int vel)
{
    tUnknownItem ev;
    tUnknownQueue eventHeader;
    tUnknownPathNode* nodeRec;
    tUnknownPathVoice* pathVoice;
    unsigned int t;
    unsigned int w;
    short k;
    short type;
    int save;

    save = vel;
    k = PATHI_routenode(id, start);
    nodeRec = (tUnknownPathNode*)(D_0044F420->Unknown34 + D_0044F420->Unknown38[k] * 4);
    pathVoice = D_0044F420->Unknown58[nodeRec->Unknown2 & 0x1F];
    while (nodeRec->Unknown0 <= 0) {
        type = nodeRec->Unknown0;
        if (type == 0) {
            pathVoice->Unknown30 = nodeRec;
            if (nodeRec->Unknown8 & 0x7C00) {
                memset(&eventHeader, 0, 0x10);
                memset(&ev, 0, 0x10);
                t = D_0044F420->Unknown54[((nodeRec->Unknown8 >> 10) & 0x1F) - 1];
                if (t & 0x80) {
                    ev.Unknown0C = 100;
                } else {
                    ev.Unknown0C = 0;
                }
                ev.Unknown0D_7 = (t >> 7) & 1;
                ev.Unknown09 = 6;
                ev.Unknown0E = 9632;
                ev.Unknown0D_0 = ((nodeRec->Unknown8 >> 10) & 0x1F) - 1;
                ev.Unknown08 = -1;
                eventHeader.Unknown04 = ev.Unknown0E;
                ev.Unknown04 = D_0044F438 + ev.Unknown0E;
                ev.Unknown00 = 0x1F000001;
                eventHeader.Unknown0C_12 = 0;
                PATHI_addaction(&eventHeader, &ev);
                PATHI_addevent(D_00517610[0].Unknown30, PATHI_copyevent(&eventHeader));
            }
            if ((nodeRec->Unknown4 & 0xE0000) == 0x20000) {
                vel = (D_0044F438 / 23) & 0x7F;
            }
            if (D_0044F424 != 0) {
                D_0044F424(D_0044F430, k);
            }
        } else if (type == -1) {
            w = *(unsigned int *)nodeRec;
            if (w & 0xF0000000) {
                if (k != pathVoice->Unknown2C) {
                    pathVoice->Unknown2C = k;
                    pathVoice->Unknown20_0 = w >> 28;
                }
            }
        } else if (type == -2) {
            vel = (D_0044F438 / 23) & 0x7F;
        } else if (type == -3) {
            PATHI_addevent(D_0044F420->Unknown30, (D_0044F420->Unknown34 + D_0044F420->Unknown40[(nodeRec->UnknownC >> 2) & 0xFFF] * 4));
        }
        t = PATHI_nextnode(k, vel);
        vel = save;
        k = PATHI_routenode(id, t);
        nodeRec = (tUnknownPathNode*)(D_0044F420->Unknown34 + D_0044F420->Unknown38[k] * 4);
    }
    return (short)PATHI_routenode(id, k);
}
#endif
