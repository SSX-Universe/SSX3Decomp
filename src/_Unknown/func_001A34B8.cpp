#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"

// The most locked peaks (of peaks 1 and 2) either human rider has (unnamed; no callers in code, no PSP counterpart).
INCLUDE_ASM("_Unknown/func_001A34B8", func_001A34B8__Fv);
#ifdef SKIP_ASM
unsigned char func_001A34B8()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    unsigned char most = 0;
    for (char player = 0; player < 2; player++) {
        int rider = players->getHumanRider(player != 0);
        unsigned char locked = 0;
        for (char peak = 1; peak < 3; peak++) {
            locked += players->isPeakLocked(rider, static_cast<eBEPeakID>(peak));
        }
        if (most < locked) {
            most = locked;
        }
    }
    return most;
}
#endif
