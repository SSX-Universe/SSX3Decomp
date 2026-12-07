#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00267DA8", disconnect__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::disconnect()
{
    channelClose();
}
#endif
