#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2DF8", PATH_loadsubbank);
#ifdef SKIP_ASM
// One part of a path's request table (12 bytes).
typedef struct {
    unsigned int Order; // the entry with the smallest one is released first
    unsigned int Size1;
    unsigned int Size2;
} tUnknownPathRequest;

// A path's request table: the entries follow the 0xC-byte header.
typedef struct {
    unsigned short Count;
    unsigned short Policy; // 0: evict the oldest bank, 1: release the smallest, 2: no limit
    unsigned int Limit1;
    unsigned int Limit2;
} tUnknownPathRequests;

typedef struct {
    char Unknown00[0x54];
    int Sound;
    char Unknown58[4];
    char Request[0x104 - 0x5C];
    unsigned int Total1;
    unsigned int Total2;
} tUnknownPathVoice;

extern unsigned char D_0044F42C; // the path system is up
extern int pflock;           // the selected path id
extern int pfstate;           // the selected path player

int PATHI_switchproject(int id);                          // selects the player
tUnknownPathVoice* PATHI_gettrackptr(int id);           // finds a path's voice
tUnknownPathRequests* PATHI_gettrackdata(int id);        // gets a path's request table
int PATH_unloadsubbank(int id, int index);               // releases a request
int pathxSND_freeoldestbank(int id);                          // frees the oldest bank
int pathxSND_loadbank(int sound, char* request, int index, int handle);

// Requests part idx on a path voice, first evicting a buffered part when the voice's limits would be exceeded
// (PATH_requestPart in DevvyDont's decomp; name kept func_). Returns -18 unless the path system is up and idle, 0 when
// nothing was requested.
int PATH_loadsubbank(int pathId, int idx, int userHandle)
{
    int ret = 0;
    tUnknownPathVoice* voice;
    tUnknownPathRequests* table;
    tUnknownPathRequest* entry;

    if (D_0044F42C != 0) {
        if (pflock != 0) {
            return -18;
        }
        if (PATHI_switchproject(-1) != 0) {
            goto ok;
        }
    }
    return -18;
ok:
    voice = PATHI_gettrackptr(pathId);
    if (voice != 0) {
        table = PATHI_gettrackdata(pathId);
        entry = (tUnknownPathRequest*)(table + 1);
        entry += idx;
        if (table != 0 && table->Policy != 2) {
            if (table->Limit1 < voice->Total1 + entry->Size1 || table->Limit2 < voice->Total2 + entry->Size2) {
                if (table->Policy == 1) {
                    unsigned int min = 0x7FFFFFFF;
                    int sel = -1;
                    int i;
                    entry = (tUnknownPathRequest*)(table + 1);
                    for (i = 0; i < table->Count; i++, entry++) {
                        if (entry->Order <= min) {
                            min = entry->Order;
                            sel = i;
                        }
                    }
                    if (sel == idx) {
                        return 0;
                    }
                    PATH_unloadsubbank(pathId, sel);
                } else if (table->Policy == 0) {
                    pathxSND_freeoldestbank(pathId);
                }
            }
        }
        ret = pathxSND_loadbank(voice->Sound, voice->Request, idx, userHandle);
    }
    pflock = 0;
    pfstate = 0;
    return ret;
}
#endif
