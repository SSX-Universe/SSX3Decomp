#include "common.h"
#include "be/beintscore.h"

INCLUDE_ASM("_Unknown/func_0015C7C0", setScoreActive__17cBEScoreInterfaceb);
#ifdef SKIP_ASM
void cBEScoreInterface::setScoreActive(bool value)
{
    instance->bIsActive = value;
}
#endif
