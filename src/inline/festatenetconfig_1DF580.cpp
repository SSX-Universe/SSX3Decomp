// Out-of-line copies of the inlines in festatenetconfig.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festateruleselect_1DF4E8.
#include "common.h"
#include "fe/festatenetconfig.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1DF580", __16cFEStateChatRoom);
#ifdef SKIP_ASM
cFEStateChatRoom::cFEStateChatRoom() : cFEStateNet(0, 0)
{
    Unknown6F8 = 0;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1DF580", onMenuGainFocus__16cFEStateChatRoomP8cUIGroup);
#ifdef SKIP_ASM
void cFEStateChatRoom::onMenuGainFocus(cUIGroup* group)
{
}
#endif
