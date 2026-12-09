// Out-of-line copies of the inlines in dsockchannel.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/commchannel_267D88.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "dsockchannel.h"
#endif
#include "network/dsockchannel.h"

INCLUDE_ASM("inline/dsockchannel_267E00", isConnected__C13cDSockChannel);

INCLUDE_ASM("inline/dsockchannel_267E00", getChannelType__C13cDSockChannel);
