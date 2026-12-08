// Out-of-line copies of the inlines in dsockchannel.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/commchannel_267D88.
#include "common.h"
#include "network/dsockchannel.h"

INCLUDE_ASM("inline/dsockchannel_267E00", isConnected__C13cDSockChannel);
#ifdef SKIP_ASM
bool cDSockChannel::isConnected() const
{
    return mState == 2;
}
#endif

INCLUDE_ASM("inline/dsockchannel_267E00", getChannelType__C13cDSockChannel);
#ifdef SKIP_ASM
int cDSockChannel::getChannelType() const
{
    return 1;
}
#endif
