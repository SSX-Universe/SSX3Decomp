#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BEC0", setUseMetricUnits__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseMetricUnits(bool use)
{
    mOption.iUseMetricUnits = use != 0;
}
#endif
