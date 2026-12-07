#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DF8", writePacket__12cCommChannelPCvi);
#ifdef SKIP_ASM
// The base channel can't send.
int cCommChannel::writePacket(const void* data, int size)
{
    return 0;
}
#endif
