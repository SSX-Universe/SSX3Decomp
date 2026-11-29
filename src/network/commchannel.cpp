#include "common.h"
#include "network/commchannel.h"

INCLUDE_ASM("network/commchannel", __12cCommChannel);
#ifdef SKIP_ASM
cCommChannel::cCommChannel()
{
    mChannelOpen = false;
    mError = false;
}
#endif

INCLUDE_ASM("network/commchannel", _$_12cCommChannel);
#ifdef SKIP_ASM
cCommChannel::~cCommChannel()
{
}
#endif

INCLUDE_ASM("network/commchannel", channelOpen__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::channelOpen()
{
    mChannelOpen = true;
    mError = false;
}
#endif

INCLUDE_ASM("network/commchannel", channelClose__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::channelClose()
{
    if (mChannelOpen) {
        mChannelOpen = false;
        mError = false;
    }
}
#endif
