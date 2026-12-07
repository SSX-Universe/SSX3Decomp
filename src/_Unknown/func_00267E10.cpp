#include "common.h"
#include "network/dsockchannel.h"

INCLUDE_ASM("_Unknown/func_00267E10", getChannelType__C13cDSockChannel);
#ifdef SKIP_ASM
int cDSockChannel::getChannelType() const
{
    return 1;
}
#endif
