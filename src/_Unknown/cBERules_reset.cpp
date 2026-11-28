#include "common.h"
#include "be/berules.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/cBERules_reset", reset__8cBERules);
#ifdef SKIP_ASM
void cBERules::reset()
{
    MEM_fill(&mRules, 0, sizeof(mRules));
}
#endif
