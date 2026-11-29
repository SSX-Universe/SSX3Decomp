#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C600", getOpponentAttributes__C19cBENetworkInterface);
#ifdef SKIP_ASM
const unsigned char* cBENetworkInterface::getOpponentAttributes() const
{
    return networkOpt.oppCharacterAttributes;
}
#endif
