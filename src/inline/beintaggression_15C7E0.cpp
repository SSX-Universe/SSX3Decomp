// Out-of-line copies of the inlines in beintaggression.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintecon_15C7D0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintaggression.h"
#endif
#include "be/beintaggression.h"

INCLUDE_ASM("inline/beintaggression_15C7E0", purgeInterface__22cBEAggressionInterface);
#ifdef SKIP_ASM
void cBEAggressionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("inline/beintaggression_15C7E0", setAggressionActive__22cBEAggressionInterfaceb);
#ifdef SKIP_ASM
void cBEAggressionInterface::setAggressionActive(bool value)
{
    instance->bIsActive = value;
}
#endif

INCLUDE_ASM("inline/beintaggression_15C7E0", __22cBEAggressionInterface);
