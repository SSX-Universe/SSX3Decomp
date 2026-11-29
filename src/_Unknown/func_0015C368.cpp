#include "common.h"
#include <string.h>
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C368", setGameName__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setGameName(const char* text)
{
    strcpy(networkOpt.strGameName, text);
}
#endif
