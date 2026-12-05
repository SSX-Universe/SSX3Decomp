#include "common.h"
#include "debug.h"

INCLUDE_ASM("_UnknownLib/PRINT_movechannel", PRINT_movechannel__F12PRINTCHANNELi);
#ifdef SKIP_ASM
// Switches a channel on or off. Channel 0 means every channel; channel 1 means every channel with real set.
void PRINT_movechannel(PRINTCHANNEL channel, int state)
{
    int i;

    if (channel == 0) {
        for (i = 0; i < 64; i++) {
            PRINTchannellist[i].enabled = state != 0;
        }
    } else if (channel == 1) {
        for (i = 0; i < 64; i++) {
            if (PRINTchannellist[i].real) {
                PRINTchannellist[i].enabled = state != 0;
            }
        }
    } else {
        PRINTchannellist[channel].enabled = state != 0;
    }
}
#endif
