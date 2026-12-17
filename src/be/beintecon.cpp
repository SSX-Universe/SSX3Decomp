#include "common.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "be/beintecon.h"
#include "be/beintnewrace.h"
#include "be/beintstat.h"

INCLUDE_ASM("be/beintecon", getThis__16cBEEconInterface);
#ifdef SKIP_ASM
// The singleton, created on first use. Its constructor leaves bIsActive alone; it is cleared here (as in the
// PSP build).
cBEEconInterface* cBEEconInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEEconInt", 0, 0) cBEEconInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintecon", getMoney__C16cBEEconInterfacei13eBECharacters);
#ifdef SKIP_ASM
// Only the two human profiles save a career.
int cBEEconInterface::getMoney(int iHuman, eBECharacters charType) const
{
    if (iHuman >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[iHuman].charProfile[charType].mMoney;
}
#endif

INCLUDE_ASM("be/beintecon", getMoney__C16cBEEconInterfacei);
#ifdef SKIP_ASM
int cBEEconInterface::getMoney(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return cBELibrary::profileLib[profile].charProfile[character].mMoney;
}
#endif

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei13eBECharacters);
#ifdef SKIP_ASM
// Only the two human profiles save a career.
unsigned int cBEEconInterface::getTotalMoneyEarned(int iHuman, eBECharacters charType) const
{
    if (iHuman >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[iHuman].charProfile[charType].mTotalMoneyEarned;
}
#endif

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei);
#ifdef SKIP_ASM
// Money is kept per character within each profile.
unsigned int cBEEconInterface::getTotalMoneyEarned(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return cBELibrary::profileLib[profile].charProfile[character].mTotalMoneyEarned;
}
#endif

INCLUDE_ASM("be/beintecon", setMoney__16cBEEconInterfaceiii);
#ifdef SKIP_ASM
void cBEEconInterface::setMoney(int profile, int character, int money)
{
    if (profile < 2) {
        cBELibrary::profileLib[profile].charProfile[character].mMoney = money;
    }
}
#endif

INCLUDE_ASM("be/beintecon", addMoney__16cBEEconInterfaceiii);
#ifdef SKIP_ASM
// Adds to the money and to the total earned, and returns the new money (players 0 and 1 only).
int cBEEconInterface::addMoney(int profile, int character, int amount)
{
    if (profile >= 2) {
        return 0;
    }
    int money = cBELibrary::profileLib[profile].charProfile[character].mMoney += amount;
    cBELibrary::profileLib[profile].charProfile[character].mTotalMoneyEarned += amount;
    return money;
}
#endif

INCLUDE_ASM("be/beintecon", addMoney__16cBEEconInterfaceii);
#ifdef SKIP_ASM
int cBEEconInterface::addMoney(int rider, int amount)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return addMoney(profile, character, amount);
}
#endif

INCLUDE_ASM("be/beintecon", reduceMoney__16cBEEconInterfacei13eBECharactersUi);
#ifdef SKIP_ASM
// Only the two human profiles have money.
int cBEEconInterface::reduceMoney(int iHuman, eBECharacters charType, unsigned int uiMoney)
{
    if (iHuman >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[iHuman].charProfile[charType].mMoney -= uiMoney;
}
#endif

INCLUDE_ASM("be/beintecon", getPeakPass__16cBEEconInterfacei13eBECharacters9eBEPeakIDb);
#ifdef SKIP_ASM
// Takes (or gives back) the pass to the second or third peak. The PSP name sounds like a getter, but the
// body sets the lock bit. Only the two human profiles have passes.
bool cBEEconInterface::getPeakPass(int profile, eBECharacters character, eBEPeakID peak, bool pass)
{
    if (profile >= 2) {
        return false;
    }
    pass = !pass; // now the lock bit
    if (peak == kPEAK_2) {
        cBELibrary::profileLib[profile].charProfile[character].bPeak2Locked = pass;
    } else if (peak == kPEAK_3) {
        cBELibrary::profileLib[profile].charProfile[character].bPeak3Locked = pass;
    }
    return true;
}
#endif

INCLUDE_RODATA("be/beintecon", D_0045A6D8);

INCLUDE_RODATA("be/beintecon", jtbl_0045A6F0);

INCLUDE_RODATA("be/beintecon", D_0045A718);

INCLUDE_ASM("be/beintecon", buyAttribute__16cBEEconInterfacei13eBECharactersi);
#ifdef SKIP_ASM
// Buys the next level of an attribute with the character's money. The cap is 55.
bool cBEEconInterface::buyAttribute(int profile, eBECharacters character, int attribute)
{
    if (profile >= 2) {
        return false;
    }
    int money = cBELibrary::profileLib[profile].charProfile[character].mMoney;
    signed char* level = 0;
    switch (attribute) {
    case kATTRIB_SPEED:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpeed;
        break;
    case kATTRIB_ACCEL:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cAccel;
        break;
    case kATTRIB_TRICK:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cTrick;
        break;
    case kATTRIB_EDGING:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cEdging;
        break;
    case kATTRIB_SPIN:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpin;
        break;
    case kATTRIB_TOUGH:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cToughness;
        break;
    case kATTRIB_STAB:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cStability;
        break;
    }
    int cost = getAttribCost(*level / 5 - 1);
    if (money < cost) {
        return false;
    }
    if (*level != 55) {
        cBELibrary::profileLib[profile].charProfile[character].mMoney -= cost;
        (*level)++;
        cBEStatInterface::getThis()->discard();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintecon", getAttribCost__16cBEEconInterfacei);
#ifdef SKIP_ASM
int cBEEconInterface::getAttribCost(int iLevel)
{
    return cBELibrary::attribCost[iLevel].iCost;
}
#endif

INCLUDE_ASM("be/beintecon", sellAttribute__16cBEEconInterfacei13eBECharactersi);
#ifdef SKIP_ASM
// Pays back the price of an attribute level (5 is the minimum). Retail then raises the level by one.
bool cBEEconInterface::sellAttribute(int profile, eBECharacters character, int attribute)
{
    if (profile >= 2) {
        return false;
    }
    signed char* level = 0;
    switch (attribute) {
    case 0:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpeed;
        break;
    case 1:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cAccel;
        break;
    case 2:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cTrick;
        break;
    case 3:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cEdging;
        break;
    case 4:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpin;
        break;
    case 5:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cToughness;
        break;
    case 6:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cStability;
        break;
    }
    if (*level == 5) {
        return false;
    }
    int cost = cBELibrary::attribCost[(*level - 1) / 5].iCost;
    cBELibrary::profileLib[profile].charProfile[character].mMoney += cost;
    (*level)++;
    return true;
}
#endif

INCLUDE_ASM("be/beintecon", getCashReward__16cBEEconInterfaceiii);
#ifdef SKIP_ASM
// The cash for a medal (0 to 3). Game events 6 to 11 pay by the peak race table, the others by location.
int cBEEconInterface::getCashReward(int medal, int location, int gameEvent)
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int cash = 0;
    if (gameEvent >= kGAMEEVENT_TIME_PEAK1 && gameEvent <= kGAMEEVENT_POINTS_PEAK3) {
        switch (medal) {
        case 0:
        case 1:
            cash = newRace->getPeakRewardAmount(gameEvent, 2);
            break;
        case 2:
            cash = newRace->getPeakRewardAmount(gameEvent, 1);
            break;
        case 3:
            cash = newRace->getPeakRewardAmount(gameEvent, 0);
            break;
        }
    } else {
        for (int i = 0; i < 17; i++) {
            if (cBELibrary::trackReward[i].Location == location) {
                switch (medal) {
                case 0:
                    cash = cBELibrary::trackReward[i].Cash[0] * 100;
                    break;
                case 1:
                    cash = cBELibrary::trackReward[i].Cash[1] * 100;
                    break;
                case 2:
                    cash = cBELibrary::trackReward[i].Cash[2] * 100;
                    break;
                case 3:
                    cash = cBELibrary::trackReward[i].Cash[3] * 100;
                    break;
                }
            }
        }
    }
    return cash;
}
#endif

INCLUDE_ASM("be/beintecon", getCollectableCash__C16cBEEconInterface9eBEPeakID);
#ifdef SKIP_ASM
// What one collectable is worth on a peak.
int cBEEconInterface::getCollectableCash(eBEPeakID peak) const
{
    switch (peak) {
    case kPEAK_1:
    default:
        return 500;
    case kPEAK_2:
        return 1000;
    case kPEAK_3:
        return 2000;
    }
}
#endif

INCLUDE_ASM("be/beintecon", getMissionCash__C16cBEEconInterfacei);
#ifdef SKIP_ASM
int cBEEconInterface::getMissionCash(int level) const
{
    switch (level) {
    case 1:
    default:
        return 2000;
    case 2:
        return 4000;
    case 3:
        return 6000;
    }
}
#endif

INCLUDE_ASM("be/beintecon", getCostForNextIncrement__16cBEEconInterfacei13eBECharactersUi);
#ifdef SKIP_ASM
// The price of the character's next level of the attribute: cBELibrary::attribCost[(level + 1) / 5] (devvy:
// getCostForNextIncrement).
int cBEEconInterface::getCostForNextIncrement(int profile, eBECharacters character, unsigned int attribute)
{
    signed char* level;
    if (profile >= 2) {
        return 0;
    }
    level = 0;
    switch (attribute) {
    case kATTRIB_SPEED:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpeed;
        break;
    case kATTRIB_ACCEL:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cAccel;
        break;
    case kATTRIB_TRICK:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cTrick;
        break;
    case kATTRIB_EDGING:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cEdging;
        break;
    case kATTRIB_SPIN:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cSpin;
        break;
    case kATTRIB_TOUGH:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cToughness;
        break;
    case kATTRIB_STAB:
        level = &cBELibrary::profileLib[profile].charProfile[character].statDB.cStability;
        break;
    }
    return cBELibrary::attribCost[(*level + 1) / 5].iCost;
}
#endif

INCLUDE_RODATA("be/beintecon", D_0045A790);

