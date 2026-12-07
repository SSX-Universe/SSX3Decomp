#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DE8", getChannelType__C12cCommChannel);
#ifdef SKIP_ASM
// The base channel's type is 0.
int cCommChannel::getChannelType() const
{
    return 0;
}
#endif
