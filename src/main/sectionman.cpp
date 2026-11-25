#include "common.h"
#include "main/game.h"
#include "main/sectionman.h"

INCLUDE_ASM("main/sectionman", __11cSectionManP5cGame);
#ifdef SKIP_ASM
cSectionMan::cSectionMan(cGame* game)
{
    mpGame = game;
    init();
}
#endif

INCLUDE_ASM("main/sectionman", _$_11cSectionMan);
#ifdef SKIP_ASM
cSectionMan::~cSectionMan()
{
}
#endif

INCLUDE_ASM("main/sectionman", init__11cSectionMan);

INCLUDE_ASM("main/sectionman", func_0022CEA8);

INCLUDE_ASM("main/sectionman", activate__11cSectionMan13eBELocationID15eSectionManMode);

INCLUDE_ASM("main/sectionman", func_0022D278);

INCLUDE_ASM("main/sectionman", func_0022D390);

INCLUDE_ASM("main/sectionman", func_0022D3D8);

INCLUDE_ASM("main/sectionman", func_0022D478);

INCLUDE_ASM("main/sectionman", func_0022D598);

INCLUDE_ASM("main/sectionman", func_0022D640);

INCLUDE_ASM("main/sectionman", func_0022D668);

INCLUDE_ASM("main/sectionman", eventbegin__11cSectionMan15eSectionManMode);

INCLUDE_RODATA("main/sectionman", D_0047B470);

INCLUDE_RODATA("main/sectionman", D_0047B480);

INCLUDE_ASM("main/sectionman", update__11cSectionMan);

INCLUDE_ASM("main/sectionman", func_0022DE58);

INCLUDE_ASM("main/sectionman", skySwap__11cSectionMan);

INCLUDE_ASM("main/sectionman", preLoadMode__11cSectionMan);

INCLUDE_ASM("main/sectionman", isPreLoadModeDone__11cSectionMan);
#ifdef SKIP_ASM
bool cSectionMan::isPreLoadModeDone()
{
    return mpGame->isPreloadedStateReady();
}
#endif

INCLUDE_ASM("main/sectionman", changeMode__11cSectionMan);

INCLUDE_ASM("main/sectionman", func_0022E078);

INCLUDE_ASM("main/sectionman", getWorldSectionIDFromBELocationID__11cSectionMan13eBELocationID);
#ifdef SKIP_ASM
// The world section of a location's first section.
int cSectionMan::getWorldSectionIDFromBELocationID(eBELocationID location)
{
    return mSectionMap[mLocationMap[location].iBESectionID[0]].iWorldSectionID;
}
#endif

INCLUDE_ASM("main/sectionman", getWorldSectionIDFromBESectionID__11cSectionMan12eBESectionID);
#ifdef SKIP_ASM
int cSectionMan::getWorldSectionIDFromBESectionID(eBESectionID id)
{
    return mSectionMap[id].iWorldSectionID;
}
#endif

INCLUDE_ASM("main/sectionman", getBESectionIDFromWorldSectionID__11cSectionMani);
#ifdef SKIP_ASM
// Returns the number of sections (50) when no section maps to the world section.
int cSectionMan::getBESectionIDFromWorldSectionID(int worldSectionID)
{
    for (int i = 0; i < 50; i++) {
        if (worldSectionID == mSectionMap[i].iWorldSectionID) {
            return i;
        }
    }
    return 50;
}
#endif

INCLUDE_ASM("main/sectionman", func_0022E118);

INCLUDE_ASM("main/sectionman", cSectionMan_setSky);

INCLUDE_ASM("main/sectionman", func_0022E228);

INCLUDE_ASM("main/sectionman", func_0022E278);

INCLUDE_ASM("main/sectionman", func_0022E288);

INCLUDE_ASM("main/sectionman", func_0022E298);

INCLUDE_ASM("main/sectionman", getNextActiveEvent__11cSectionManP16tSectionManEvent);
#ifdef SKIP_ASM
// Walks the active event list: pass 0 to get the first event.
tSectionManEvent* cSectionMan::getNextActiveEvent(tSectionManEvent* event)
{
    if (event) {
        return event->pNext;
    }
    return m_pActiveEventList;
}
#endif

INCLUDE_ASM("main/sectionman", func_0022E360);

