// Out-of-line copies of the inlines in beintstat.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintnetwork_15C660.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintstat.h"
#endif
#include "be/beintstat.h"

INCLUDE_ASM("inline/beintstat_15C678", purgeInterface__16cBEStatInterface);
#ifdef SKIP_ASM
void cBEStatInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("inline/beintstat_15C678", setStatActive__16cBEStatInterfaceb);
#ifdef SKIP_ASM
void cBEStatInterface::setStatActive(bool value)
{
    instance->bIsActive = value;
}
#endif

INCLUDE_ASM("inline/beintstat_15C678", __16cBEStatInterface);
