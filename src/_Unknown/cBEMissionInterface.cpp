#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintmission.h"
#endif
#include "be/beintmission.h"

INCLUDE_ASM("_Unknown/cBEMissionInterface", purgeInterface__19cBEMissionInterface);
#ifdef SKIP_ASM
void cBEMissionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("_Unknown/cBEMissionInterface", getNextSessionID__C19cBEMissionInterface);
// The inline accessor's out-of-line copy (#pragma implementation of be/beintmission.h).

INCLUDE_ASM("_Unknown/cBEMissionInterface", setNextSessionID__19cBEMissionInterfaceUi);
// The inline accessor's out-of-line copy (#pragma implementation of be/beintmission.h).

INCLUDE_ASM("_Unknown/cBEMissionInterface", setMissionActive__19cBEMissionInterfaceb);
#ifdef SKIP_ASM
void cBEMissionInterface::setMissionActive(bool value)
{
    instance->bIsActive = value;
}
#endif

// The default constructor, an out-of-line copy (#pragma implementation).
INCLUDE_ASM("_Unknown/cBEMissionInterface", __19cBEMissionInterface);
