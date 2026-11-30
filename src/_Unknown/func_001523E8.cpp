#include "common.h"

INCLUDE_ASM("_Unknown/func_001523E8", func_001523E8__13cBEProfileLib9eBEPeakID);
#ifdef SKIP_ASM
#include "be/belibrary.h"

bool cBEProfileLib::func_001523E8(eBEPeakID peak)
{
    unsigned int masks[3] = { 0x64923, 0x18924C, 0x21A490 };
    return (mVisitLocFlags & masks[peak]) != 0;
}
#endif
