#include "common.h"
#include "be/beintstat.h"
#include "bx/memman.h"

INCLUDE_ASM("be/beintstat", getThis__16cBEStatInterface);
#ifdef SKIP_ASM
// The statistics interface singleton, created on first use.
cBEStatInterface* cBEStatInterface::getThis()
{
    if (instance == 0) {
        // The tag is shared with cBECharacterInterface in the retail game.
        cBEStatInterface* stats = new ("BECharInt", 0, 0) cBEStatInterface;
        instance = stats;
        stats->bIsActive = false;
        stats->discard();
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintstat", submit__16cBEStatInterface);

INCLUDE_ASM("be/beintstat", discard__16cBEStatInterface);

INCLUDE_ASM("be/beintstat", func_00148158);

INCLUDE_ASM("be/beintstat", func_001482D0);

INCLUDE_ASM("be/beintstat", func_00148328);

INCLUDE_ASM("be/beintstat", setSpeed__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setSpeed(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cSpeed = value;
}
#endif

INCLUDE_ASM("be/beintstat", getSpeed__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getSpeed(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cSpeed;
}
#endif

INCLUDE_ASM("be/beintstat", setAccel__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setAccel(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cAccel = value;
}
#endif

INCLUDE_ASM("be/beintstat", getAccel__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getAccel(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cAccel;
}
#endif

INCLUDE_ASM("be/beintstat", setTrick__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setTrick(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cTrick = value;
}
#endif

INCLUDE_ASM("be/beintstat", getTrick__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getTrick(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cTrick;
}
#endif

INCLUDE_ASM("be/beintstat", setEdging__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setEdging(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cEdging = value;
}
#endif

INCLUDE_ASM("be/beintstat", getEdging__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getEdging(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cEdging;
}
#endif

INCLUDE_ASM("be/beintstat", setSpin__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setSpin(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cSpin = value;
}
#endif

INCLUDE_ASM("be/beintstat", getSpin__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getSpin(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cSpin;
}
#endif

INCLUDE_ASM("be/beintstat", setToughness__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setToughness(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cToughness = value;
}
#endif

INCLUDE_ASM("be/beintstat", getToughness__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getToughness(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cToughness;
}
#endif

INCLUDE_ASM("be/beintstat", setStability__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setStability(int rider, int value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    currentStat[profile][character].cStability = value;
}
#endif

INCLUDE_ASM("be/beintstat", getStability__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getStability(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return currentStat[profile][character].cStability;
}
#endif

INCLUDE_ASM("be/beintstat", getStatLevel__C16cBEStatInterfacei);

INCLUDE_ASM("be/beintstat", setStatLevel__16cBEStatInterfaceii);

INCLUDE_ASM("be/beintstat", func_00148B50);

INCLUDE_ASM("be/beintstat", func_00148B78);

INCLUDE_ASM("be/beintstat", func_00148BA0);

INCLUDE_ASM("be/beintstat", func_00148BC8);

INCLUDE_ASM("be/beintstat", func_00148BF0);

INCLUDE_ASM("be/beintstat", func_00148C18);

INCLUDE_ASM("be/beintstat", func_00148C40);

INCLUDE_ASM("be/beintstat", func_00148C68);

INCLUDE_ASM("be/beintstat", func_00148C90);

INCLUDE_ASM("be/beintstat", func_00148CB8);

INCLUDE_ASM("be/beintstat", func_00148CE0);

INCLUDE_ASM("be/beintstat", func_00148D08);

INCLUDE_ASM("be/beintstat", func_00148D30);

INCLUDE_ASM("be/beintstat", func_00148D58);

INCLUDE_ASM("be/beintstat", getBrakingAttrib__C16cBEStatInterfaceii);

INCLUDE_ASM("be/beintstat", getEdgingAttrib__C16cBEStatInterfaceii);

INCLUDE_ASM("be/beintstat", getCollisionAttrib__C16cBEStatInterfaceii);

