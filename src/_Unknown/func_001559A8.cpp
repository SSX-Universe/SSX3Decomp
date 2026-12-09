#include "common.h"
#include "be/beintscore.h"
#include "be/belibrary.h"
#include "be/bedbprofile.h"

INCLUDE_ASM("_Unknown/func_001559A8", func_001559A8__17cBEScoreInterfacei13eBELocationID12eBEGameEventi);
#ifdef SKIP_ASM
// Stores a medal in the rider's character's record for an event at a location; nothing when the race is on a game
// path or the rider's profile is 3 or more (devvy: setBestMedalOnTrack).
void cBEScoreInterface::func_001559A8(int rider, eBELocationID location, eBEGameEvent gameEvent, int medal)
{
    if (cBELibrary::raceDB.cGamePath != 0) {
        return;
    }
    int profile = cBELibrary::getProfileIndex(rider);
    if ((unsigned int)profile >= 3) {
        return;
    }
    int character = cBELibrary::getCharacterID(rider);
    reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(profile, character))->func_00152528(location, gameEvent, medal);
}
#endif
