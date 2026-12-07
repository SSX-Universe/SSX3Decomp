#include "common.h"
#include "network/dsockchannel.h"

INCLUDE_ASM("_Unknown/func_00256BA8", getLatency__C13cDSockChannel);
#ifdef SKIP_ASM
float cDSockChannel::getLatency() const
{
    return mLatency;
}
#endif
