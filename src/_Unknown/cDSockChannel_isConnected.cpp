#include "common.h"
#include "network/dsockchannel.h"

INCLUDE_ASM("_Unknown/cDSockChannel_isConnected", isConnected__C13cDSockChannel);
#ifdef SKIP_ASM
bool cDSockChannel::isConnected() const
{
    return mState == 2;
}
#endif
