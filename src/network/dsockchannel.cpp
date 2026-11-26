#include "common.h"
#include "network/dsockchannel.h"

INCLUDE_ASM("network/dsockchannel", __13cDSockChannel);
#ifdef SKIP_ASM
cDSockChannel::cDSockChannel()
{
    mState = 0;
    mGameUtil = 0;
    mGameLink = 0;
    mLatency = 0.1f;
    mPacketError = false;
}
#endif

INCLUDE_ASM("network/dsockchannel", func_002566E8);

INCLUDE_ASM("network/dsockchannel", func_00256730);

INCLUDE_ASM("network/dsockchannel", func_002567E0);

INCLUDE_ASM("network/dsockchannel", listen__13cDSockChannelPcUs);

INCLUDE_ASM("network/dsockchannel", connect__13cDSockChannelPcUs);

INCLUDE_ASM("network/dsockchannel", func_00256998);

