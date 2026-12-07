#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"

INCLUDE_ASM("_Unknown/func_00256AA8", updateConnected__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::updateConnected()
{
    NetGameLinkStatT* stat = NetGameLinkStatus(mGameLink);
    if (stat) {
        if ((int)(stat->tick - stat->rcvdlast) > 30000) {
            mState = 3;
            mError = true;
            return;
        }
        if (!stat->isconn) {
            disconnect();
            mError = true;
            return;
        }
        float late = stat->late * 0.001f;
        if (late > 1.0f) {
            late = 1.0f;
        }
        mLatency = (mLatency * 4.0f + late) * 0.2f;
    }
    if (mPacketError) {
        mState = 4;
        mError = true;
    }
}
#endif
