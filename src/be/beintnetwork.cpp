#include "common.h"
#include <string.h>
#include "be/berules.h"
#include "bx/memman.h"
#include "be/beintnetwork.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("be/beintnetwork", getThis__19cBENetworkInterface);
#ifdef SKIP_ASM
// The singleton, created on first use. Its constructor leaves bIsActive alone; it is cleared here (as in the
// PSP build).
cBENetworkInterface* cBENetworkInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BENetworkInt", 0, 0) cBENetworkInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintnetwork", submit__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::submit()
{
    cBELibrary::networkDB = networkOpt;
}
#endif

INCLUDE_ASM("be/beintnetwork", discard__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::discard()
{
    networkOpt = cBELibrary::networkDB;
}
#endif

INCLUDE_ASM("be/beintnetwork", getSyncDataSize__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getSyncDataSize() const
{
    return 0xc44;
}
#endif

INCLUDE_ASM("be/beintnetwork", getSyncData__C19cBENetworkInterfaceiPv);
#ifdef SKIP_ASM
// Packs what the other machines need of this player: the race, the players, the rules and the player's career.
void cBENetworkInterface::getSyncData(int player, void* data) const
{
    tBENetworkSyncData* sync = static_cast<tBENetworkSyncData*>(data);
    sync->bIsBamLocation = cBENewRaceInterface::bIsBamLocation;
    sync->mNextLocation = cBENewRaceInterface::mNextLocation;
    sync->raceDB = cBELibrary::raceDB;
    for (int i = 0; i < 6; i++) {
        sync->players[i] = cBELibrary::playerDB[i];
    }
    sync->player = cBELibrary::playerDB[player];
    int character = cBELibrary::playerDB[player].cCharacterID;
    sync->cCharacterID = character;
    sync->rules.MyRules = cBERules::mRules.MyRules;
    sync->rules.Bragging[0] = cBERules::mRules.Bragging[0];
    sync->rules.Bragging[1] = cBERules::mRules.Bragging[1];
    for (int i = 0; i < 525; i++) {
        sync->slots[i] = cBELibrary::profileLib[player][character].Unknown290[i];
    }
    for (int i = 0; i < 26; i++) {
        sync->mScoreStats[i] = cBELibrary::profileLib[player][character].mScoreStats[i];
    }
    sync->statDB = cBELibrary::profileLib[player][character].statDB;
    for (int i = 0; i < 85; i++) {
        sync->bagt.Slots[i] = cBELibrary::profileLib[player][character].UnknownBE6.Slots[i];
    }
}
#endif

INCLUDE_ASM("be/beintnetwork", setSyncData__19cBENetworkInterfaceiPv);
#ifdef SKIP_ASM
// Unpacks another machine's sync record: the host's race, players and rules, then the player's own record
// and career.
void cBENetworkInterface::setSyncData(int player, void* data)
{
    tBENetworkSyncData* sync = static_cast<tBENetworkSyncData*>(data);
    cBENewRaceInterface::bIsBamLocation = sync->bIsBamLocation;
    cBENewRaceInterface::mNextLocation = sync->mNextLocation;
    cBELibrary::raceDB = sync->raceDB;
    cBE::getBE()->getInterface(kInt_Newrace)->discard();
    if (!networkOpt.bIsHost) {
        for (int i = 2; i < 6; i++) {
            cBELibrary::playerDB[i] = sync->players[i];
        }
    }
    cBELibrary::playerDB[player] = sync->player;
    cBE::getBE()->getInterface(kInt_Newplayer)->discard();
    int character = sync->cCharacterID;
    if (!networkOpt.bIsHost) {
        cBERules::mRules.MyRules = sync->rules.MyRules;
    }
    cBERules::mRules.Bragging[player] = sync->rules.Bragging[player];
    cBELibrary::profileLib[player][character].func_00151600(character, 1);
    cBELibrary::profileLib[player][0].func_00156810();
    for (int i = 0; i < 525; i++) {
        cBELibrary::profileLib[player][character].Unknown290[i] = sync->slots[i];
    }
    for (int i = 0; i < 26; i++) {
        cBELibrary::profileLib[player][character].mScoreStats[i] = sync->mScoreStats[i];
    }
    cBELibrary::profileLib[player][character].statDB = sync->statDB;
    for (int i = 0; i < 85; i++) {
        cBELibrary::profileLib[player][character].UnknownBE6.Slots[i] = sync->bagt.Slots[i];
    }
    cBE::getBE()->getInterface(kInt_BAGT)->discard();
}
#endif

INCLUDE_ASM("be/beintnetwork", copyProfile__19cBENetworkInterfaceii);
#ifdef SKIP_ASM
void cBENetworkInterface::copyProfile(int source, int destination)
{
    cBEProfileLib* from = &cBELibrary::profileLib[source][0];
    cBEProfileLib* to = &cBELibrary::profileLib[destination][0];
    to->copy(from);
}
#endif

INCLUDE_ASM("be/beintnetwork", preInitBE__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::preInitBE()
{
    cBELibrary::profileLib[2][0].func_001567B8(0);
    if (!networkOpt.bIsHost) {
        cBELibrary::playerDB[1] = cBELibrary::playerDB[0];
        copyProfile(0, 1);
    }
    func_0014EB08();
}
#endif

INCLUDE_ASM("be/beintnetwork", postInitBE__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::postInitBE()
{
    cBE::getBE()->getInterface(kInt_Stat)->discard();
    cBE::getBE()->getInterface(kInt_Aggression)->discard();
    func_0014EB08();
}
#endif

INCLUDE_ASM("be/beintnetwork", func_0014EB08__19cBENetworkInterface);
#ifdef SKIP_ASM
// 97.4%: same stores in another order (docs/problematic_functions.md).
// Swaps the two players' bragging rights (fast recovery, full boost at the start, starting points and head start).
void cBENetworkInterface::func_0014EB08()
{
    tBEBraggingRights saved = cBERules::mRules.Bragging[0];
    cBERules::mRules.Bragging[0].StartFullBoost = cBERules::mRules.Bragging[1].StartFullBoost;
    cBERules::mRules.Bragging[0].FastRecovery = cBERules::mRules.Bragging[1].FastRecovery;
    cBERules::mRules.Bragging[0].HeadStartSecs = cBERules::mRules.Bragging[1].HeadStartSecs;
    cBERules::mRules.Bragging[0].StartingPoints = cBERules::mRules.Bragging[1].StartingPoints;
    cBERules::mRules.Bragging[1].StartingPoints = saved.StartingPoints;
    cBERules::mRules.Bragging[1].HeadStartSecs = saved.HeadStartSecs;
    cBERules::mRules.Bragging[1].StartFullBoost = saved.StartFullBoost;
    cBERules::mRules.Bragging[1].FastRecovery = saved.FastRecovery;
}
#endif

INCLUDE_ASM("be/beintnetwork", func_0014EBB8__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0014EBB8(const char* str)
{
    strcpy(networkOpt.Unknown498, str);
}
#endif

INCLUDE_ASM("be/beintnetwork", func_0014EBD8__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0014EBD8(const char* str)
{
    strcpy(networkOpt.Unknown488, str);
}
#endif

INCLUDE_ASM("be/beintnetwork", backupCharProfile__19cBENetworkInterfacei);
#ifdef SKIP_ASM
extern cBEPlayerDB D_00534A88[6]; // the players saved by backupCharProfile (see docs/unnamed_symbols.md)

// Saves the player's current character record and every player's settings.
void cBENetworkInterface::backupCharProfile(int player)
{
    cBELibrary::profileLib[player][0].backupCharProfile(cBELibrary::playerDB[player].cCharacterID);
    for (int i = 0; i < 6; i++) {
        D_00534A88[i] = cBELibrary::playerDB[i];
    }
}
#endif

INCLUDE_ASM("be/beintnetwork", restoreCharProfile__19cBENetworkInterfacei);
#ifdef SKIP_ASM
// Puts the saved character record and players back (a client also copies player 1 to player 0 first), and
// drops the edits in the player and BAGT interfaces.
void cBENetworkInterface::restoreCharProfile(int player)
{
    cBELibrary::profileLib[player][0].restoreCharProfile();
    if (!networkOpt.bIsHost) {
        cBELibrary::playerDB[0] = cBELibrary::playerDB[1];
    }
    for (int i = 1; i < 6; i++) {
        cBELibrary::playerDB[i] = D_00534A88[i];
    }
    cBE::getBE()->getInterface(kInt_Newplayer)->discard();
    cBE::getBE()->getInterface(kInt_BAGT)->discard();
}
#endif

