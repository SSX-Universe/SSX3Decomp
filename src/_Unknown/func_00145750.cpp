#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_00145750", getRival__C19cBENewRaceInterface);
#ifdef SKIP_ASM
// The rival of the human rider at this peak.
int cBENewRaceInterface::getRival() const
{
    int charID = cBENewPlayerInterface::getThis()->getRiderCharID(
        cBENewPlayerInterface::getThis()->getHumanRider(false));
    switch (getLocationPeak(newRace.iLocationIdx)) {
    case kPEAK_1:
        return charID == 3 ? 5 : 3;
    case kPEAK_2:
        return charID == 7 ? 4 : 7;
    case kPEAK_3:
        return charID == 8 ? 6 : 8;
    default:
        return 3;
    }
}
#endif
