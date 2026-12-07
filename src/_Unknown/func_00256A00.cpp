#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"

INCLUDE_ASM("_Unknown/func_00256A00", update__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::update()
{
    switch (mState) {
    case 1:
        updateConnecting();
        break;
    case 2:
        updateConnected();
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
}
#endif
