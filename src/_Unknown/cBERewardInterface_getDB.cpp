#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getDB", getDB__18cBERewardInterface);
#ifdef SKIP_ASM
// The reward table (see docs/unnamed_symbols.md).
extern cBERewardDB D_004C3E98;

cBERewardDB* cBERewardInterface::getDB()
{
    return &D_004C3E98;
}
#endif
