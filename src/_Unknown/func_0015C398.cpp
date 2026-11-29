#include "common.h"
#include <string.h>
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C398", setPassword__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setPassword(const char* text)
{
    strcpy(networkOpt.strPassword, text);
}
#endif
