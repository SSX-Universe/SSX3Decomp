#include "common.h"
#include "be/bedbprofile.h"

INCLUDE_ASM("be/bedbprofile", func_001513B8);

INCLUDE_ASM("be/bedbprofile", func_001515B8);

INCLUDE_ASM("be/bedbprofile", func_00151600__13cBEProfileLibii);

INCLUDE_ASM("be/bedbprofile", func_001519E0);

INCLUDE_ASM("be/bedbprofile", func_00151A88);

INCLUDE_ASM("be/bedbprofile", func_00151BD0);

INCLUDE_ASM("be/bedbprofile", func_00151C20);

INCLUDE_ASM("be/bedbprofile", func_00151C48);

INCLUDE_ASM("be/bedbprofile", func_00151C90);

INCLUDE_ASM("be/bedbprofile", func_00151EF0);

INCLUDE_ASM("be/bedbprofile", func_001520E8);

INCLUDE_ASM("be/bedbprofile", func_001521F0);

INCLUDE_ASM("be/bedbprofile", func_00152340);

INCLUDE_ASM("be/bedbprofile", func_00152368);

INCLUDE_ASM("be/bedbprofile", getScoreStats__16cBECharProfileDB13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
tBETrackScore* cBECharProfileDB::getScoreStats(eBELocationID location, eBEGameEvent event)
{
    int type = cBELibrary::getScoreType(location, event);
    return type != 26 ? &mScoreStats[type] : 0;
}
#endif

