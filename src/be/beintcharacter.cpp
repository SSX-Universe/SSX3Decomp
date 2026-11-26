#include "common.h"
#include "bx/memman.h"
#include "be/belibrary.h"
#include "be/beintcharacter.h"

INCLUDE_ASM("be/beintcharacter", getThis__21cBECharacterInterface);
#ifdef SKIP_ASM
// Same behaviour, 92-93%: retail stores the inlined constructor's fields before `instance`, this build
// stores `instance` first (see docs/problematic_functions.md, the getThis singletons).
cBECharacterInterface* cBECharacterInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BECharInt", 0, 0) cBECharacterInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintcharacter", getName__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getName(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].cName;
}
#endif

INCLUDE_ASM("be/beintcharacter", getShortName__21cBECharacterInterfacei);
#ifdef SKIP_ASM
// Cheat characters 10-29 have their own short names; everyone else uses the character table.
const char* cBECharacterInterface::getShortName(int rider)
{
    static const char sCheatShortNames[20][8] = {
        "Brodi", "Eddie", "JP", "Luther", "Marisol", "Marty", "Seeiah", "Hiro", "Jurgen", "Luther",
        "Stretch", "Cudmore", "Bun San", "Churchl", "Gutless", "Snowbal", "Legend", "? Rider", "Canhuck", "Myth",
    };
    int character = cBELibrary::getCharacterID(rider);
    int cheat = cBELibrary::getCheatCharacterID(rider);
    if (cheat >= 10 && cheat < 30) {
        return sCheatShortNames[cheat - 10];
    }
    return cBELibrary::characterDB[character].cShortName;
}
#endif

INCLUDE_ASM("be/beintcharacter", func_0014EEC8);

INCLUDE_ASM("be/beintcharacter", func_0014EF00);

INCLUDE_ASM("be/beintcharacter", getWeight__21cBECharacterInterfacei);
#ifdef SKIP_ASM
int cBECharacterInterface::getWeight(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].iWeight;
}
#endif

INCLUDE_ASM("be/beintcharacter", getIsGoofyFoot__C21cBECharacterInterfacei);
#ifdef SKIP_ASM
bool cBECharacterInterface::getIsGoofyFoot(int rider) const
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].bIsGoofyFoot;
}
#endif

INCLUDE_ASM("be/beintcharacter", getScale__C21cBECharacterInterfacei);

