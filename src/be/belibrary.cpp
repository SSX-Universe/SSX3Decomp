#include "common.h"
#include "be/belibrary.h"

INCLUDE_ASM("be/belibrary", __10cBELibrary);

INCLUDE_ASM("be/belibrary", func_001499A8);

INCLUDE_ASM("be/belibrary", newProfile__10cBELibraryc);

INCLUDE_ASM("be/belibrary", loadData__10cBELibrary);

INCLUDE_ASM("be/belibrary", func_0014A078__Fv);
#ifdef SKIP_ASM
void func_0014A078() {}
#endif

INCLUDE_ASM("be/belibrary", getCharacterID__10cBELibraryi);

INCLUDE_ASM("be/belibrary", getCheatCharacterID__10cBELibraryi);
#ifdef SKIP_ASM
int cBELibrary::getCheatCharacterID(int rider)
{
    return playerDB[raceDB.playerID[rider]].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/belibrary", getProfileIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The profile a rider plays on: 0 or 1 for a human, 2 for a computer rider (no controller).
int cBELibrary::getProfileIndex(int rider)
{
    cBEPlayerDB& player = playerDB[raceDB.playerID[rider]];
    if (player.iControllerID == -1) {
        return 2;
    }
    return player.iHumanID;
}
#endif

INCLUDE_ASM("be/belibrary", getRiderIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The rider slot played by the given profile, or -1 when no rider uses it.
int cBELibrary::getRiderIndex(int profile)
{
    const int* playerID = raceDB.playerID;
    for (int i = 0; i < 6; i++) {
        if (playerDB[playerID[i]].iHumanID == profile) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/belibrary", func_0014A180__Fv);
#ifdef SKIP_ASM
void func_0014A180() {}
#endif

INCLUDE_ASM("be/belibrary", writeToData__10cBELibraryPv);

INCLUDE_ASM("be/belibrary", readFromData__10cBELibraryPv);

INCLUDE_ASM("be/belibrary", func_0014AB20);

INCLUDE_ASM("be/belibrary", getScoreType__10cBELibrary13eBELocationID12eBEGameEvent);

INCLUDE_RODATA("be/belibrary", D_0045A2E0);

INCLUDE_RODATA("be/belibrary", D_0045A2F8);

