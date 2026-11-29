#include "common.h"
#include "be/beintoption.h"
#include <string.h>

INCLUDE_ASM("_Unknown/func_0015C188", setQuickKeyMessage__18cBEOptionInterfaceiPCc);
#ifdef SKIP_ASM
void cBEOptionInterface::setQuickKeyMessage(int message, const char* text)
{
    strcpy(mOption.QuickKeyMessage[message], text);
}
#endif
