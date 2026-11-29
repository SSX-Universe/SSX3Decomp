#include "common.h"
#include "be/beintplayer.h"

INCLUDE_ASM("_Unknown/func_0015BCB0", setNewPlayerActive__21cBENewPlayerInterfaceb);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setNewPlayerActive(bool value)
{
    instance->bIsActive = value;
}
#endif
