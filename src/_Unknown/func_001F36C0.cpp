#include "common.h"
#include "main/bxloadindicator.h"

INCLUDE_ASM("_Unknown/func_001F36C0", Show__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Show(eLoadIndicator indicator)
{
    mLoadIndicators |= 1 << indicator;
}
#endif
