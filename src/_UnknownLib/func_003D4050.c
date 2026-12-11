#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4050", PATHI_nodeevent);
#ifdef SKIP_ASM
// A path event item (16 bytes) and the segment record PATHI_beatinfo fills in.
typedef struct {
    int Unknown00;
    int Unknown04;
    unsigned char Unknown08;
    unsigned char Unknown09; // the item type
    unsigned char Unknown0A;
    unsigned char Unknown0B;
    short Unknown0C;
    char Unknown0E;
    char Unknown0F;
} tUnknownPathItem;

typedef struct {
    char Unknown00[0x18];
    int Unknown18; // the segment's start time
    char Unknown1C[4];
} tUnknownPathSegment;

typedef struct {
    int Unknown00; // the current voice, negative when none
    char Unknown04[0x30];
    char* Unknown34; // the node records (4 bytes each)
    short* Unknown38; // the node index by node number
    char Unknown3C[0x1C];
    int Unknown58[1]; // the voice players (indexed past the end)
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];

void* func_memset(void* dest, int value, int size) __asm__("memset"); // not the builtin, as retail calls it
void PATHI_beatinfo(int voicePlayer, tUnknownPathSegment* segment);
void PATHI_addaction(void* header, tUnknownPathItem* item);
void* PATHI_copyevent(void* header);
void PATHI_addevent(int mask, void* event);

// Posts an event that starts path node idx on its own voice (PATHI_postNodeStart in DevvyDont's decomp; name kept
// func_), after the current voice's segment when one is playing. Does nothing when the node's voice slot is empty.
// Returns the queued copy of the event, or 0.
void* PATHI_nodeevent(int idx)
{
    tUnknownPathItem item;
    tUnknownPathItem eventHeader;
    tUnknownPathSegment buf;
    tUnknown0044F420* pathPlayer = D_0044F420[0];
    char* nodeRec = pathPlayer->Unknown34 + pathPlayer->Unknown38[idx] * 4;
    void* eventCopy = 0;
    int k, voiceMask;
    if (nodeRec != 0) {
        k = *(unsigned short*)(nodeRec + 2) & 0x1F;
        if (pathPlayer->Unknown58[k] != 0) {
            voiceMask = (int)((1L << k) | 0x11000000);
            func_memset(&eventHeader, 0, 0x10);
            func_memset(&item, 0, 0x10);
            if (D_0044F420[0]->Unknown00 >= 0) {
                PATHI_beatinfo(D_0044F420[0]->Unknown58[D_0044F420[0]->Unknown00], &buf);
                item.Unknown09 = 2;
                item.Unknown00 = voiceMask;
                *(int*)&item.Unknown0C = buf.Unknown18 - 10;
                PATHI_addaction(&eventHeader, &item);
            }
            item.Unknown09 = 4;
            item.Unknown00 = voiceMask;
            item.Unknown08 = (*(unsigned int*)nodeRec >> 21) & 0x3F;
            item.Unknown0C = idx;
            item.Unknown0E = -1;
            PATHI_addaction(&eventHeader, &item);
            eventCopy = PATHI_copyevent(&eventHeader);
            PATHI_addevent(voiceMask, eventCopy);
        }
    }
    return eventCopy;
}
#endif
