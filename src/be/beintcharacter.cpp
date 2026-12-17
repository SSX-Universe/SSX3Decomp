#include "common.h"
#include "bx/memman.h"
#include "be/belibrary.h"
#include "be/beintcharacter.h"
#include "be/beintnewrace.h"
#include "be/be.h"

INCLUDE_ASM("be/beintcharacter", getThis__21cBECharacterInterface);
#ifdef SKIP_ASM
// The singleton, created on first use. Its constructor leaves bIsActive alone; it is cleared here (as in the
// PSP build).
cBECharacterInterface* cBECharacterInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BECharInt", 0, 0) cBECharacterInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintcharacter", getName__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getName(int iRiderID)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(iRiderID)].cName;
}
#endif

INCLUDE_ASM("be/beintcharacter", getShortName__21cBECharacterInterfacei);
#ifdef SKIP_ASM
// Cheat characters 10-29 have their own short names; everyone else uses the character table.
const char* cBECharacterInterface::getShortName(int iRiderID)
{
    static const char sCheatShortNames[20][8] = {
        "Brodi", "Eddie", "JP", "Luther", "Marisol", "Marty", "Seeiah", "Hiro", "Jurgen", "Luther",
        "Stretch", "Cudmore", "Bun San", "Churchl", "Gutless", "Snowbal", "Legend", "? Rider", "Canhuck", "Myth",
    };
    int character = cBELibrary::getCharacterID(iRiderID);
    int cheat = cBELibrary::getCheatCharacterID(iRiderID);
    if (cheat >= 10 && cheat < 30) {
        return sCheatShortNames[cheat - 10];
    }
    return cBELibrary::characterDB[character].cShortName;
}
#endif

INCLUDE_ASM("be/beintcharacter", getShortNameByCharacter__21cBECharacterInterfaceii);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getShortNameByCharacter(int character, int field)
{
    if (field >= 10 && field < 30) {
        return cBELibrary::cheatCharacterDB[field - 10];
    }
    return cBELibrary::characterDB[character].cShortName;
}
#endif

INCLUDE_ASM("be/beintcharacter", getNickName__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getNickName(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].cNickName;
}
#endif

INCLUDE_ASM("be/beintcharacter", getWeight__21cBECharacterInterfacei);
#ifdef SKIP_ASM
int cBECharacterInterface::getWeight(int iRiderID)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(iRiderID)].iWeight;
}
#endif

INCLUDE_ASM("be/beintcharacter", getIsGoofyFoot__C21cBECharacterInterfacei);
#ifdef SKIP_ASM
bool cBECharacterInterface::getIsGoofyFoot(int iRiderID) const
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(iRiderID)].bIsGoofyFoot;
}
#endif

INCLUDE_ASM("be/beintcharacter", getScale__C21cBECharacterInterfacei);
#ifdef SKIP_ASM
// The rider's model scale. Cheat characters have their own scales (for AI riders only on a game path);
// mission characters are 0.8.
float cBECharacterInterface::getScale(int iRiderID) const
{
    int characterID = cBELibrary::getCharacterID(iRiderID);
    int cheatID = cBELibrary::getCheatCharacterID(iRiderID);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (cheatID != 0 && (race->getGamePath() || iRiderID)) {
        switch (cheatID) {
        case 10:
            return 0.98f;
        case 11:
        case 14:
            return 0.85f;
        case 29:
            return 2.0f;
        case 28:
            return 0.7f;
        case 26:
            return 1.5f;
        case 20:
            return 1.2f;
        case 22:
        case 23:
            return 1.3f;
        case 15:
        case 17:
            return 0.75f;
        case 13:
        case 18:
        case 19:
        case 21:
            return 1.0f;
        default:
            return 0.9f;
        }
    }
    if (cBENewPlayerInterface::isMissionMan(iRiderID)) {
        return 0.8f;
    }
    return cBELibrary::characterDB[characterID].fScale * 0.01f;
}
#endif

INCLUDE_ASM("be/beintcharacter", func_0014F100__Fv);
#ifdef SKIP_ASM
void func_0014F100() {}
#endif

INCLUDE_ASM("be/beintcharacter", getBloodType__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getBloodType(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].cBloodType;
}
#endif

INCLUDE_ASM("be/beintcharacter", getIsFemale__C21cBECharacterInterfacei);
#ifdef SKIP_ASM
bool cBECharacterInterface::getIsFemale(int iRiderID) const
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(iRiderID)].bIsFemale;
}
#endif

INCLUDE_ASM("be/beintcharacter", getAge__21cBECharacterInterfacei);
#ifdef SKIP_ASM
int cBECharacterInterface::getAge(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].iAge;
}
#endif

INCLUDE_ASM("be/beintcharacter", getHeight__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getHeight(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].cHeight;
}
#endif

INCLUDE_ASM("be/beintcharacter", getNationality__21cBECharacterInterfacei);
#ifdef SKIP_ASM
const char* cBECharacterInterface::getNationality(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].cNationality;
}
#endif

INCLUDE_ASM("be/beintcharacter", getVoiceID__21cBECharacterInterfacei);
#ifdef SKIP_ASM
int cBECharacterInterface::getVoiceID(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].iVoiceID;
}
#endif
