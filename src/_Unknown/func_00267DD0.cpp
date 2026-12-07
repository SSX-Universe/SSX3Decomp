#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DD0", isConnected__C12cCommChannel);
#ifdef SKIP_ASM
bool cCommChannel::isConnected() const
{
    return false;
}
#endif
