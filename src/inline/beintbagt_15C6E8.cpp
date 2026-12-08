// Out-of-line copies of the inlines in beintbagt.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintsavefile_15C6D8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintbagt.h"
#endif
#include "be/beintbagt.h"

INCLUDE_ASM("inline/beintbagt_15C6E8", purgeInterface__16cBEBAGTInterface);
#ifdef SKIP_ASM
void cBEBAGTInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("inline/beintbagt_15C6E8", setBAGTActive__16cBEBAGTInterfaceb);
#ifdef SKIP_ASM
void cBEBAGTInterface::setBAGTActive(bool value)
{
    instance->bIsActive = value;
}
#endif

INCLUDE_ASM("inline/beintbagt_15C6E8", __16cBEBAGTInterface);
