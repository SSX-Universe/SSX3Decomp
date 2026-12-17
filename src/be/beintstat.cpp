#include "common.h"
#include "be/beintstat.h"
#include "be/beintplayer.h"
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
#ifdef SKIP_ASM
// Saves the edited attribute levels into the profiles.
void cBEStatInterface::submit()
{
    for (int character = 0; character < 10; character++) {
        cBELibrary::profileLib[0].charProfile[character].statDB = currentStat[0][character];
        cBELibrary::profileLib[1].charProfile[character].statDB = currentStat[1][character];
        cBELibrary::profileLib[2].charProfile[character].statDB = currentStat[2][character];
    }
}
#endif

INCLUDE_ASM("be/beintstat", discard__16cBEStatInterface);
#ifdef SKIP_ASM
// Restores the edited attribute levels from the profiles.
void cBEStatInterface::discard()
{
    for (int character = 0; character < 10; character++) {
        currentStat[0][character] = cBELibrary::profileLib[0].charProfile[character].statDB;
        currentStat[1][character] = cBELibrary::profileLib[1].charProfile[character].statDB;
        currentStat[2][character] = cBELibrary::profileLib[2].charProfile[character].statDB;
    }
}
#endif

INCLUDE_ASM("be/beintstat", getStatFromProfile__16cBEStatInterfaceii);
#ifdef SKIP_ASM
// One saved attribute level of a profile's character (0-6 in tBEStatDB order); -1 for any other index.
char cBEStatInterface::getStatFromProfile(int profile, int stat)
{
    int character = cBELibrary::getCharacterID(profile);
    switch (stat) {
    case kATTRIB_SPEED:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cSpeed;
    case kATTRIB_ACCEL:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cAccel;
    case kATTRIB_TRICK:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cTrick;
    case kATTRIB_EDGING:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cEdging;
    case kATTRIB_SPIN:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cSpin;
    case kATTRIB_TOUGH:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cToughness;
    case kATTRIB_STAB:
        return cBELibrary::profileLib[profile].charProfile[character].statDB.cStability;
    default:
        return -1;
    }
}
#endif

INCLUDE_ASM("be/beintstat", getStatDefault__C16cBEStatInterfacei);
#ifdef SKIP_ASM
tBEStatDefault cBEStatInterface::getStatDefault(int character) const
{
    return cBELibrary::statDefault[character];
}
#endif

INCLUDE_ASM("be/beintstat", getRiderStatDefault__C16cBEStatInterfacei);
#ifdef SKIP_ASM
tBEStatDefault cBEStatInterface::getRiderStatDefault(int rider) const
{
    return cBELibrary::statDefault[cBELibrary::getCharacterID(rider)];
}
#endif

INCLUDE_ASM("be/beintstat", setSpeed__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setSpeed(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cSpeed = var;
}
#endif

INCLUDE_ASM("be/beintstat", getSpeed__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getSpeed(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cSpeed;
}
#endif

INCLUDE_ASM("be/beintstat", setAccel__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setAccel(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cAccel = var;
}
#endif

INCLUDE_ASM("be/beintstat", getAccel__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getAccel(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cAccel;
}
#endif

INCLUDE_ASM("be/beintstat", setTrick__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setTrick(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cTrick = var;
}
#endif

INCLUDE_ASM("be/beintstat", getTrick__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getTrick(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cTrick;
}
#endif

INCLUDE_ASM("be/beintstat", setEdging__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setEdging(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cEdging = var;
}
#endif

INCLUDE_ASM("be/beintstat", getEdging__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getEdging(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cEdging;
}
#endif

INCLUDE_ASM("be/beintstat", setSpin__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setSpin(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cSpin = var;
}
#endif

INCLUDE_ASM("be/beintstat", getSpin__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getSpin(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cSpin;
}
#endif

INCLUDE_ASM("be/beintstat", setToughness__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setToughness(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cToughness = var;
}
#endif

INCLUDE_ASM("be/beintstat", getToughness__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getToughness(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cToughness;
}
#endif

INCLUDE_ASM("be/beintstat", setStability__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setStability(int iRider, int var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    currentStat[profile][character].cStability = var;
}
#endif

INCLUDE_ASM("be/beintstat", getStability__C16cBEStatInterfacei);
#ifdef SKIP_ASM
int cBEStatInterface::getStability(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return currentStat[profile][character].cStability;
}
#endif

INCLUDE_ASM("be/beintstat", getStatLevel__C16cBEStatInterfacei);
#ifdef SKIP_ASM
// The average of the seven attributes, each counted in steps of 5; at least 1.
int cBEStatInterface::getStatLevel(int iRider) const
{
    int total = getAccel(iRider) / 5;
    total += getEdging(iRider) / 5;
    total += getSpeed(iRider) / 5;
    total += getSpin(iRider) / 5;
    total += getToughness(iRider) / 5;
    total += getStability(iRider) / 5;
    total += getTrick(iRider) / 5;
    int level = total / 7;
    if (level <= 0) {
        level = 1;
    }
    return level;
}
#endif

INCLUDE_ASM("be/beintstat", setStatLevel__16cBEStatInterfaceii);
#ifdef SKIP_ASM
void cBEStatInterface::setStatLevel(int iRider, int iLevel)
{
    int value = iLevel * 5;
    setAccel(iRider, value);
    setEdging(iRider, value);
    setSpeed(iRider, value);
    setSpin(iRider, value);
    setToughness(iRider, value);
    setStability(iRider, value);
    setTrick(iRider, value);
}
#endif

INCLUDE_ASM("be/beintstat", setHumanSpeed__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanSpeed(int profile, int value, int character)
{
    currentStat[profile][character].cSpeed = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanSpeed__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanSpeed(int profile, int character) const
{
    return currentStat[profile][character].cSpeed;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanAccel__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanAccel(int profile, int value, int character)
{
    currentStat[profile][character].cAccel = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanAccel__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanAccel(int profile, int character) const
{
    return currentStat[profile][character].cAccel;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanTrick__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanTrick(int profile, int value, int character)
{
    currentStat[profile][character].cTrick = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanTrick__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanTrick(int profile, int character) const
{
    return currentStat[profile][character].cTrick;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanEdging__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanEdging(int profile, int value, int character)
{
    currentStat[profile][character].cEdging = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanEdging__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanEdging(int profile, int character) const
{
    return currentStat[profile][character].cEdging;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanSpin__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanSpin(int profile, int value, int character)
{
    currentStat[profile][character].cSpin = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanSpin__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanSpin(int profile, int character) const
{
    return currentStat[profile][character].cSpin;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanToughness__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanToughness(int profile, int value, int character)
{
    currentStat[profile][character].cToughness = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanToughness__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanToughness(int profile, int character) const
{
    return currentStat[profile][character].cToughness;
}
#endif

INCLUDE_ASM("be/beintstat", setHumanStability__16cBEStatInterfaceiii);
#ifdef SKIP_ASM
void cBEStatInterface::setHumanStability(int profile, int value, int character)
{
    currentStat[profile][character].cStability = value;
}
#endif

INCLUDE_ASM("be/beintstat", getHumanStability__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
int cBEStatInterface::getHumanStability(int profile, int character) const
{
    return currentStat[profile][character].cStability;
}
#endif

INCLUDE_ASM("be/beintstat", getBrakingAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getBrakingAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cEdging / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxEdging;
}
#endif

INCLUDE_ASM("be/beintstat", getEdgingAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getEdgingAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cEdging / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxEdging;
}
#endif

INCLUDE_ASM("be/beintstat", getCollisionAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getCollisionAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cToughness / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxToughness;
}
#endif

INCLUDE_ASM("be/beintstat", getStrikingAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getStrikingAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cToughness / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxToughness;
}
#endif

INCLUDE_ASM("be/beintstat", getLandingAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getLandingAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cStability / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxStability;
}
#endif

INCLUDE_ASM("be/beintstat", getBalanceAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getBalanceAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cStability / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxStability;
}
#endif

INCLUDE_ASM("be/beintstat", getRecoveryAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getRecoveryAttrib(int rider, int level) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    if (cBENewPlayerInterface::isMissionMan(rider)) {
        return 0.5f;
    }
    int value;
    if (level > 0) {
        value = level;
    } else {
        value = currentStat[profile][character].cStability / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxStability;
}
#endif

INCLUDE_ASM("be/beintstat", getAccelerationAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getAccelerationAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cAccel / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxAccel;
}
#endif

INCLUDE_ASM("be/beintstat", getSpeedAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getSpeedAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cSpeed / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxSpeed;
}
#endif

INCLUDE_ASM("be/beintstat", getSpinAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getSpinAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cSpin / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxSpin;
}
#endif

INCLUDE_ASM("be/beintstat", getTrickAttrib__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
float cBEStatInterface::getTrickAttrib(int iRider, int overrideAttribLevel) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    if (cBENewPlayerInterface::isMissionMan(iRider)) {
        return 0.5f;
    }
    int value;
    if (overrideAttribLevel > 0) {
        value = overrideAttribLevel;
    } else {
        value = currentStat[profile][character].cTrick / 5;
    }
    return static_cast<float>(value) / cBELibrary::statDefault[character].cMaxTrick;
}
#endif

INCLUDE_ASM("be/beintstat", shouldCelebrateTrick__C16cBEStatInterfaceii);
#ifdef SKIP_ASM
bool cBEStatInterface::shouldCelebrateTrick(int iRider, int iPoints) const
{
    if (cBENewPlayerInterface::isMissionMan(iRider))
        return false;
    // the trick score a rider needs to celebrate, by stat level
    int minScore[11] = { 3000, 5000, 7000, 9000, 12000, 15000, 20000, 25000, 30000, 40000, 50000 };
    int level = getStatLevel(iRider) - 1;
    int last = 10; // the table's last index
    int index;
    if (level >= 0) {
        index = level;
        if (last < index)
            index = last;
    } else {
        index = 0;
    }
    return iPoints >= minScore[index];
}
#endif

INCLUDE_RODATA("be/beintstat", D_0045A2B0);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cBEStatInterface* cBEStatInterface::instance = 0;
#endif
