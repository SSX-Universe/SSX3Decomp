#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE378", SNDPKTPLAYI_voicetopackethandle);
#ifdef SKIP_ASM
/* Only what this function uses is declared (see src/snd/cmn/spktplay.cpp for the packet player's own view). */
typedef struct {
    volatile int shandle; /* the player voice handle (volatile: retail does not fill the call delay slot with this load) */
} tUnknownPacketChan;

typedef struct {
    char Unknown000[0x304];
    tUnknownPacketChan* ppc[1]; /* the packet player slots, sndgs's maxstreams of them */
} tUnknownPacketState;

typedef struct {
    char Unknown00[0x46];
    unsigned char maxstreams;
} tUnknownSndGlobals;

extern tUnknownSndGlobals sndgs;
extern tUnknownPacketState sndpps;
int SNDVOICEI_get__Fi(int handle);

/* Returns the packet player slot whose voice is the given one (name from the PSP map), -1 if none. */
int SNDPKTPLAYI_voicetopackethandle(int key)
{
    int i;
    for (i = 0; i < sndgs.maxstreams; i++) {
        tUnknownPacketChan* chan = sndpps.ppc[i];
        if (chan != 0 && SNDVOICEI_get__Fi(chan->shandle) == key) {
            return i;
        }
    }
    return -1;
}
#endif
