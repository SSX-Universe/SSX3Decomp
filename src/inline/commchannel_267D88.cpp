// Out-of-line copies of the inlines in commchannel.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00267468.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "commchannel.h"
#endif
#include "network/commchannel.h"

INCLUDE_ASM("inline/commchannel_267D88", isChannelOpen__C12cCommChannel);
// The header inline accessors' out-of-line copies (#pragma implementation of network/commchannel.h).

INCLUDE_ASM("inline/commchannel_267D88", setError__12cCommChannel);
// The header inline accessor's out-of-line copy (#pragma implementation of network/commchannel.h).

INCLUDE_ASM("inline/commchannel_267D88", getError__C12cCommChannel);
// The header inline accessor's out-of-line copy (#pragma implementation of network/commchannel.h).

INCLUDE_ASM("inline/commchannel_267D88", disconnect__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::disconnect()
{
    channelClose();
}
#endif

INCLUDE_ASM("inline/commchannel_267D88", update__12cCommChannel);
#ifdef SKIP_ASM
void cCommChannel::update() {}
#endif

INCLUDE_ASM("inline/commchannel_267D88", isConnected__C12cCommChannel);
#ifdef SKIP_ASM
bool cCommChannel::isConnected() const
{
    return false;
}
#endif

INCLUDE_ASM("inline/commchannel_267D88", getLatency__C12cCommChannel);
#ifdef SKIP_ASM
float cCommChannel::getLatency() const
{
    return 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("inline/commchannel_267D88", getChannelType__C12cCommChannel);
#ifdef SKIP_ASM
// The base channel's type is 0.
int cCommChannel::getChannelType() const
{
    return 0;
}
#endif

INCLUDE_ASM("inline/commchannel_267D88", readPacket__12cCommChannelPvi);
#ifdef SKIP_ASM
// The base channel has nothing to read.
int cCommChannel::readPacket(void* data, int size)
{
    return 0;
}
#endif

INCLUDE_ASM("inline/commchannel_267D88", writePacket__12cCommChannelPCvi);
#ifdef SKIP_ASM
// The base channel can't send.
int cCommChannel::writePacket(const void* data, int size)
{
    return 0;
}
#endif
