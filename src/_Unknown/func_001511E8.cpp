#include "common.h"
#include "be/beintecon.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/func_001511E8", func_001511E8__16cBEEconInterfacei13eBECharactersUi);
#ifdef SKIP_ASM
// The price of the character's next level of the attribute: kAttributeCostTable[(level + 1) / 5] (devvy:
// getCostForNextIncrement).
int cBEEconInterface::func_001511E8(int profile, eBECharacters character, unsigned int attribute)
{
    signed char* level;
    if (profile >= 2) {
        return 0;
    }
    level = 0;
    switch (attribute) {
    case kATTRIB_SPEED:
        level = &cBELibrary::profileLib[profile][character].statDB.cSpeed;
        break;
    case kATTRIB_ACCEL:
        level = &cBELibrary::profileLib[profile][character].statDB.cAccel;
        break;
    case kATTRIB_TRICK:
        level = &cBELibrary::profileLib[profile][character].statDB.cTrick;
        break;
    case kATTRIB_EDGING:
        level = &cBELibrary::profileLib[profile][character].statDB.cEdging;
        break;
    case kATTRIB_SPIN:
        level = &cBELibrary::profileLib[profile][character].statDB.cSpin;
        break;
    case kATTRIB_TOUGH:
        level = &cBELibrary::profileLib[profile][character].statDB.cToughness;
        break;
    case kATTRIB_STAB:
        level = &cBELibrary::profileLib[profile][character].statDB.cStability;
        break;
    }
    return kAttributeCostTable[(*level + 1) / 5].Cost;
}
#endif
