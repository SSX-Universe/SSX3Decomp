#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("_Unknown/func_00255840", channelClose__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::channelClose()
{
    if (mChannelOpen) {
        mChannelOpen = false;
        mError = false;
    }
}
#endif
