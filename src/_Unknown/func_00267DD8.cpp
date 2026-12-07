#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DD8", getLatency__C12cCommChannel);
#ifdef SKIP_ASM
float cCommChannel::getLatency() const
{
    return 1.0f / 60.0f;
}
#endif
