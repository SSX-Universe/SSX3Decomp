#include "common.h"
#include "be/bedbprofile.h"
#include "be/belibrary.h"
#include "be/beintscore.h"

INCLUDE_ASM("_Unknown/func_001558F8", getBestMedalOnTrack__17cBEScoreInterfacei13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
int cBEScoreInterface::getBestMedalOnTrack(int player, eBELocationID location, eBEGameEvent gameEvent)
{
    if (cBELibrary::raceDB.cGamePath == 0) {
        int profileIndex = cBELibrary::getProfileIndex(player);
        if (static_cast<unsigned int>(profileIndex) < 3) {
            cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(
                &cBELibrary::getCareer(profileIndex, cBELibrary::getCharacterID(player)));
            tBETrackScore* stats = profile->getScoreStats(location, gameEvent);
            if (stats) {
                return stats->BestMedal;
            }
        }
    }
    return -1;
}
#endif
