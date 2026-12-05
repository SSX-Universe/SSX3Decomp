#include "common.h"
#include "debug.h"

// One print channel (PSP type PRINTCHANNELINFO). Size 0x8.
struct tUnknownPrintChannelInfo {
    /* 0x0 */ const char* name;
    /* 0x4 */ unsigned int enabled : 1;
    /* 0x4 */ unsigned int real : 1;
    /* 0x4 */ unsigned int pad : 30;
};

extern tUnknownPrintChannelInfo D_00450E08[64]; // PRINTchannellist on the PSP

INCLUDE_ASM("_UnknownLib/PRINT_movechannel", PRINT_movechannel__F12PRINTCHANNELi);
#ifdef SKIP_ASM
// Switches a channel on or off. Channel 0 means every channel; channel 1 means every channel with real set.
void PRINT_movechannel(PRINTCHANNEL channel, int state)
{
    int i;

    if (channel == 0) {
        for (i = 0; i < 64; i++) {
            D_00450E08[i].enabled = state != 0;
        }
    } else if (channel == 1) {
        for (i = 0; i < 64; i++) {
            if (D_00450E08[i].real) {
                D_00450E08[i].enabled = state != 0;
            }
        }
    } else {
        D_00450E08[channel].enabled = state != 0;
    }
}
#endif
