#include "common.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/func_00147F10", getFirstPlayerDifficulty);
#ifdef SKIP_ASM
// The difficulty level of the first player: the freestyle one for 0 and the race one otherwise (unnamed).
extern "C" short getFirstPlayerDifficulty(int unused, int mode)
{
    int character = cBELibrary::getCharacterID(0);
    if (mode) {
        return cBELibrary::profileLib[0][character].RaceDifference;
    }
    return cBELibrary::profileLib[0][character].FreestyleDifference;
}
#endif
