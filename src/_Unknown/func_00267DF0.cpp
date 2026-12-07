#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DF0", readPacket__12cCommChannelPvi);
#ifdef SKIP_ASM
// The base channel has nothing to read.
int cCommChannel::readPacket(void* data, int size)
{
    return 0;
}
#endif
