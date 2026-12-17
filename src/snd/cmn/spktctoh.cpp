#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle__Fi);
#ifdef SKIP_ASM
/* Only what this function uses is declared (see src/snd/cmn/spktplay.cpp for the packet player's own view). */
typedef struct {
    volatile int shandle; /* the player voice handle (volatile: retail does not fill the call delay slot with this load) */
} tPacketChan;

typedef struct {
    int callbackindex; /* PSP SNDPACKETSTATE names (the full type is in spktplay.cpp) */
    char spcb[0x300];
    tPacketChan* ppc[1]; /* the packet player slots, sndgs's maxstreams of them */
} tPacketState;

extern tPacketState sndpps;

/* Returns the packet player slot whose voice is the given one (name from the PSP map), -1 if none. */
int SNDPKTPLAYI_voicetopackethandle(int key)
{
    int i;
    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        tPacketChan* chan = sndpps.ppc[i];
        if (chan != 0 && SNDVOICEI_get(chan->shandle) == key) {
            return i;
        }
    }
    return -1;
}
#endif
