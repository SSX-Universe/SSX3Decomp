#include "common.h"
#include "online/commchannel.h"

INCLUDE_ASM("online/commchannel", __12cCommChannel);
#ifdef SKIP_ASM
cCommChannel::cCommChannel()
{
    mChannelOpen = false;
    mError = false;
}
#endif

INCLUDE_ASM("online/commchannel", _$_12cCommChannel);

INCLUDE_ASM("online/commchannel", channelOpen__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::channelOpen()
{
    mChannelOpen = true;
    mError = false;
}
#endif

