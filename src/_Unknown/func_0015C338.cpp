#include "common.h"
#include <string.h>
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C338", setHostName__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setHostName(const char* text)
{
    strcpy(networkOpt.strHostName, text);
}
#endif
