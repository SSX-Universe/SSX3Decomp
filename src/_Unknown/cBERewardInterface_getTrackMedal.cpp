#include "common.h"
#include "be/beintreward.h"
#include "be/belibrary.h"
#include "be/bedbprofile.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getTrackMedal", getTrackMedal__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
int cBERewardInterface::getTrackMedal(int rider, int character, int gameEvent, int location) const
{
    // The career record starts with the PSP's cBECharProfileDB part, which holds the score tables.
    cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(rider, character));
    tBETrackScore* score =
        profile->getScoreStats(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(gameEvent));

    if (!score) {
        return -1;
    }
    return score->BestMedal;
}
#endif
