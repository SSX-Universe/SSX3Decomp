#include "common.h"
#include <string.h>
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C5C8", setOpponentAttributes__19cBENetworkInterfacePCUc);
#ifdef SKIP_ASM
void cBENetworkInterface::setOpponentAttributes(const unsigned char* attributes)
{
    memcpy(networkOpt.oppCharacterAttributes, attributes, 7);
}
#endif
