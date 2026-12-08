#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"

INCLUDE_ASM("_Unknown/cDSockChannel", update__13cDSockChannel);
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

INCLUDE_ASM("_Unknown/cDSockChannel", updateConnecting__13cDSockChannel);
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

INCLUDE_ASM("_Unknown/cDSockChannel", updateConnected__13cDSockChannel);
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

INCLUDE_ASM("_Unknown/cDSockChannel", getLatency__C13cDSockChannel);
#ifdef SKIP_ASM
float cDSockChannel::getLatency() const
{
    return mLatency;
}
#endif
