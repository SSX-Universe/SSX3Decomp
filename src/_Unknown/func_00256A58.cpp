#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"

INCLUDE_ASM("_Unknown/func_00256A58", updateConnecting__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::updateConnecting()
{
    void* comm = NetGameUtilComplete(mGameUtil);
    if (comm) {
        mGameLink = NetGameLinkCreate(comm, 0, 0x237C);
        if (mGameLink) {
            mState = 2;
        }
    }
}
#endif
