#include "common.h"
#include "be/berules.h"

INCLUDE_ASM("_Unknown/func_0014F898", func_0014F898__8cBERules);
#ifdef SKIP_ASM
// Swaps the two players' bragging rights.
void cBERules::func_0014F898()
{
    tBEBraggingRights temp = mRules.Bragging[0];
    mRules.Bragging[0] = mRules.Bragging[1];
    mRules.Bragging[1] = temp;
}
#endif
