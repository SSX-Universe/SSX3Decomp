// Out-of-line copies of the inlines in commchannel.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow network/all_in_one_network.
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

INCLUDE_ASM("inline/commchannel_267D88", update__12cCommChannel);

INCLUDE_ASM("inline/commchannel_267D88", isConnected__C12cCommChannel);

INCLUDE_ASM("inline/commchannel_267D88", getLatency__C12cCommChannel);

INCLUDE_ASM("inline/commchannel_267D88", getChannelType__C12cCommChannel);

INCLUDE_ASM("inline/commchannel_267D88", readPacket__12cCommChannelPvi);

INCLUDE_ASM("inline/commchannel_267D88", writePacket__12cCommChannelPCvi);
