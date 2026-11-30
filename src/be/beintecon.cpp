#include "common.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "be/beintecon.h"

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
int cBEEconInterface::getMoney(int profile, eBECharacters character) const
{
    if (profile >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[profile][character].mMoney;
}
#endif

INCLUDE_ASM("be/beintecon", getMoney__C16cBEEconInterfacei);
#ifdef SKIP_ASM
int cBEEconInterface::getMoney(int aiIndex) const
{
    int profile = cBELibrary::getProfileIndex(aiIndex);
    int character = cBELibrary::getCharacterID(aiIndex);
    return cBELibrary::profileLib[profile][character].mMoney;
}
#endif

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei13eBECharacters);
#ifdef SKIP_ASM
// Only the two human profiles save a career.
unsigned int cBEEconInterface::getTotalMoneyEarned(int profile, eBECharacters character) const
{
    if (profile >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[profile][character].mTotalMoneyEarned;
}
#endif

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei);
#ifdef SKIP_ASM
// Money is kept per character within each profile.
unsigned int cBEEconInterface::getTotalMoneyEarned(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return cBELibrary::profileLib[profile][character].mTotalMoneyEarned;
}
#endif

INCLUDE_ASM("be/beintecon", func_00150A58__16cBEEconInterfaceiii);
#ifdef SKIP_ASM
void cBEEconInterface::func_00150A58(int profile, int character, int money)
{
    if (profile < 2) {
        cBELibrary::profileLib[profile][character].mMoney = money;
    }
}
#endif

INCLUDE_ASM("be/beintecon", func_00150A90__16cBEEconInterfaceiii);
#ifdef SKIP_ASM
// Adds to the money and to the total earned, and returns the new money (players 0 and 1 only).
int cBEEconInterface::func_00150A90(int profile, int character, int amount)
{
    if (profile >= 2) {
        return 0;
    }
    int money = cBELibrary::profileLib[profile][character].mMoney += amount;
    cBELibrary::profileLib[profile][character].mTotalMoneyEarned += amount;
    return money;
}
#endif

INCLUDE_ASM("be/beintecon", func_00150AE0__16cBEEconInterfaceii);
#ifdef SKIP_ASM
int cBEEconInterface::func_00150AE0(int rider, int amount)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return func_00150A90(profile, character, amount);
}
#endif

INCLUDE_ASM("be/beintecon", reduceMoney__16cBEEconInterfacei13eBECharactersUi);
#ifdef SKIP_ASM
// Only the two human profiles have money.
int cBEEconInterface::reduceMoney(int profile, eBECharacters character, unsigned int amount)
{
    if (profile >= 2) {
        return 0;
    }
    return cBELibrary::profileLib[profile][character].mMoney -= amount;
}
#endif

INCLUDE_ASM("be/beintecon", func_00150B88);

INCLUDE_ASM("be/beintecon", func_00150C20);

INCLUDE_ASM("be/beintecon", func_00150E50__16cBEEconInterfacei);

INCLUDE_ASM("be/beintecon", func_00150E68);

INCLUDE_ASM("be/beintecon", func_00151040__16cBEEconInterfaceiii);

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

