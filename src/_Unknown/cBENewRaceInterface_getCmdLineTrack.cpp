#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/cBENewRaceInterface_getCmdLineTrack", getCmdLineTrack__C19cBENewRaceInterface);
#ifdef SKIP_ASM
cBXString cBENewRaceInterface::getCmdLineTrack() const
{
    return commandLineTrack;
}
#endif
