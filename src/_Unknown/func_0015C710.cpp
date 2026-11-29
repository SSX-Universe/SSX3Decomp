#include "common.h"
#include "be/beintbagt.h"

INCLUDE_ASM("_Unknown/func_0015C710", setBAGTActive__16cBEBAGTInterfaceb);
#ifdef SKIP_ASM
void cBEBAGTInterface::setBAGTActive(bool value)
{
    instance->bIsActive = value;
}
#endif
