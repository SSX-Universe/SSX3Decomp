#include "common.h"
#include "be/beintscore.h"

INCLUDE_ASM("_Unknown/func_0015C738", purgeInterface__17cBEScoreInterface);
#ifdef SKIP_ASM
void cBEScoreInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
