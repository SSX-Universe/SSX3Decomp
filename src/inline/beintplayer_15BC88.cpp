// Out-of-line copies of the inlines in beintplayer.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintnewrace_15BC70.
#include "common.h"
#include "be/beintplayer.h"

INCLUDE_ASM("inline/beintplayer_15BC88", purgeInterface__21cBENewPlayerInterface);
#ifdef SKIP_ASM
void cBENewPlayerInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("inline/beintplayer_15BC88", setNewPlayerActive__21cBENewPlayerInterfaceb);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setNewPlayerActive(bool value)
{
    instance->bIsActive = value;
}
#endif
