#include "common.h"
#include <string.h>
#include "be/bedbprofile.h"
#include "be/bedbbolt.h"
#include "be/beintbolt.h"
#include "be/beintbagt.h"
#include "realmem.h"
#include "bx/memman.h"

INCLUDE_ASM("be/bedbprofile", _$_13cBEProfileLib);
#ifdef SKIP_ASM
cBEProfileLib::~cBEProfileLib()
{
    delete[] Unknown288;
    Unknown288 = 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001513B8__13cBEProfileLib);
#ifdef SKIP_ASM
extern tBERelationDB D_004A1218[];
extern const char D_0045A7A8[];

void cBEProfileLib::func_001513B8()
{
    cUnknownBoltDB* db = &gBoltDB;
    int numDefaults = db->func_0014DC40(UnknownBC0);
    tUnknownBoltRecord0C* defaults = db->func_0014DC50(UnknownBC0);
    for (int i = 0; i < numDefaults; i++, defaults++) {
        func_00151C90(defaults->Unknown06, 1);
    }
    for (int i = 0; i < Unknown28C; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        if (slot->Unknown2 & 0x10) {
            slot->Unknown2 |= 0x26;
        }
    }
    int numBolts = db->func_0014D988(UnknownBC0);
    tUnknownCharBolt* bolt = db->func_0014D998(UnknownBC0);
    bool changed = false;
    for (int j = 0; j < numBolts; j++, bolt++) {
        if (bolt->getUnknown0E() == 0) {
            findSlot(bolt->BoltID)->Unknown2 |= 2;
        } else if (bolt->getUnknown0E() == -1) {
            findSlot(bolt->BoltID)->Unknown2 |= 2;
            func_00151C90(bolt->BoltID, 1);
            changed = true;
        }
    }
    if (changed) {
        for (int k = 0; k < Unknown28C; k++) {
            tBEProfileSlot* slot = &Unknown290[k];
            if (slot->Unknown2 & 0x10) {
                slot->Unknown2 |= 6;
            } else {
                slot->Unknown2 &= ~4;
            }
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001515B8__13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::func_001515B8()
{
    int count = Unknown28C;
    for (int i = 0; i < count; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        if (slot->Unknown2 & 4) {
            slot->Unknown2 |= 0x10;
        } else {
            slot->Unknown2 &= ~0x10;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151600__13cBEProfileLibii);
#ifdef SKIP_ASM
// Resets one character's career record; with resetSlots, the bolt slot table too.
void cBEProfileLib::func_00151600(int character, int resetSlots)
{
    if (resetSlots) {
        func_00151A88(character);
    }
    bPeak1RivalPtsChallengePlayed = 0;
    bPeak2RivalPtsChallengePlayed = 0;
    bPeak3RivalPtsChallengePlayed = 0;
    bPeak1RivalTimeChallengePlayed = 0;
    bPeak2RivalTimeChallengePlayed = 0;
    bPeak3RivalTimeChallengePlayed = 0;
    bPeak2Locked = 1;
    bPeak3Locked = 1;
    bPeak1TimeRCLocked = 1;
    bPeak2TimeRCLocked = 1;
    bPeak3TimeRCLocked = 1;
    bPeak1FreeRCLocked = 1;
    bPeak2FreeRCLocked = 1;
    bPeak3FreeRCLocked = 1;
    bPeak1TCLocked = 1;
    bPeak2TCLocked = 1;
    bPeak3TCLocked = 1;
    bPeak1FCLocked = 1;
    bPeak2FCLocked = 1;
    bPeak3FCLocked = 1;
    bFirstTimeWorldCircuit = true;
    RaceDifficulty = 1;
    RaceDifference = 0;
    FreestyleDifficulty = 1;
    FreestyleDifference = 0;
    mVisitLocFlags = 0;
    int i; // one counter for the first three loops, as retail's register use shows
    memset(mPeakMainEventMedals, 0, sizeof(mPeakMainEventMedals));
    tBETrackScore score;
    memset(&score, 0, sizeof(score));
    score.BestMedal = -1;
    // Retail writes all the scores 17 times over.
    for (i = 0; i < 17; i++) {
        for (int j = 0; j < 26; j++) {
            mScoreStats[j] = score;
        }
    }
    for (i = 0; i < 1; i++) {
        for (int location = 0; location < 23; location++) {
            memset(mCollectibles[location][i].uiCollectedBits, 0,
                sizeof(mCollectibles[location][i].uiCollectedBits));
            mCollectibles[location][i].cTotalCollected = 0;
        }
    }
    for (i = 0; i < 88; i++) {
        mMissions[i].bIsLocked = cBELibrary::missionInfo[i].bStartLocked;
        mMissions[i].bIsReady = 1;
        mMissions[i].bIsAvailable = 0;
        mMissions[i].bIsCompleted = 0;
        mMissions[i].bIsShowIcon = cBELibrary::missionInfo[i].bStartShowIcon;
    }
    memset(&statDB, 1, sizeof(statDB));
    statDB = cBELibrary::statDefault[character].start;
    mMoney = 0;
    mTotalMoneyEarned = 0;
    func_001519E0(UnknownBC0);
    func_00150558(UnknownBC0, &UnknownBE6);
    memset(mCareerHighlights, 0, sizeof(mCareerHighlights));
    memset(&mCareerBests, 0, sizeof(mCareerBests));
    Messages.Count = 0;
    for (int message = 0; message < 25; message++) {
        tUnknownMessageEntry& entry = Messages.Entries[message]; // the reference gives retail's code
        entry.Item = 0;
        Messages.ReadFlags &= ~(1 << message);
    }
    for (int flag = 0; flag < 61; flag++) {
        setFlag(flag, false);
    }
    MEM_fill(UnknownF28, 0, 4);
    MEM_fill(bPosters, 0, 0x50);
    mRadioMode = 0;
    locLastHub = kLOCATION_HUB_A;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001519E0__13cBEProfileLibi);
#ifdef SKIP_ASM
void cBEProfileLib::func_001519E0(int character)
{
    tBERelationDB relation = D_004A1218[0];
    for (int i = 0; i < 10; i++) {
        mAggression[i] = relation;
        if (i == D_004406F8[character].Unknown4) {
            mAggression[i].aggState = kAGG_FRIEND;
            mAggression[i].aggLevel = kAGG_NONE;
        } else if (i == D_004406F8[character].Unknown8) {
            mAggression[i].aggState = kAGG_ENEMY;
            mAggression[i].aggLevel = kAGG_MOD;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151A88__13cBEProfileLibi);
#ifdef SKIP_ASM
void cBEProfileLib::func_00151A88(int character)
{
    tUnknownCharBolt* bolt = gBoltDB.func_0014D998(character);
    int numBolts = gBoltDB.func_0014D988(character);
    UnknownBC0 = character;
    Unknown28C = numBolts;
    if (Unknown288 == 0) {
        Unknown288 = new (D_0045A7A8, 0, 0) short[D_004A11E8];
    }
    int i;
    for (i = 0; i < D_004A11E8; i++) {
        Unknown288[i] = -1;
    }
    for (i = 0; i < numBolts; i++, bolt++) {
        Unknown290[i].Unknown2 = 0;
        Unknown290[i].Unknown0 = bolt->getBoltID();
        Unknown288[bolt->getBoltID()] = i;
    }
    for (i = numBolts; i < 525; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        slot->Unknown0 = -1;
        slot->Unknown2 = 0;
    }
    func_001513B8();
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151BD0__13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::func_00151BD0()
{
    for (int i = 0; i < Unknown28C; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        if (slot->Unknown2 & 0x20) {
            slot->Unknown2 |= 0x16;
        } else {
            slot->Unknown2 &= ~0x10;
            slot->Unknown2 &= ~4;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C20__13cBEProfileLibi);
#ifdef SKIP_ASM
int cBEProfileLib::func_00151C20(int slot)
{
    if (slot >= Unknown28C) {
        return -1;
    } else {
        return (slot + Unknown290)->Unknown0;
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C48__13cBEProfileLibib);
#ifdef SKIP_ASM
void cBEProfileLib::func_00151C48(int id, bool value)
{
    int slot = Unknown288[id];
    tBEProfileSlot* entry = slot >= 0 ? &Unknown290[slot] : 0;
    if (value) {
        entry->Unknown2 |= 2;
    } else {
        entry->Unknown2 &= ~2;
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C90__13cBEProfileLibib);
#ifdef SKIP_ASM
int cBEProfileLib::func_00151C90(int boltID, bool equip)
{
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    tUnknownCharBolt* bolt = db->getBolt(UnknownBC0, boltID);
    tBEProfileSlot* slot = findSlot(boltID);
    int exclusive = bolt->Unknown34 & 1;
    bool always = false;
    if (bolt->Unknown34 & 8)
        always = true;
    bool wasEquipped = slot->isEquipped();
    if (equip) {
        slot->Unknown2 |= 0x10;
    } else {
        slot->Unknown2 &= ~0x10;
    }
    if (equip) {
        if (wasEquipped) {
            return 1;
        }
        if (exclusive) {
            int parent = bolt->ParentBoltID;
            tUnknownCharBolt* other = db->func_0014D558(UnknownBC0, parent);
            int count = db->func_0014D4C8(UnknownBC0, parent);
            for (int i = 0; i < count; i++, other++) {
                if (other->BoltID != boltID) {
                    int index = Unknown288[other->BoltID];
                    if (index >= 0) {
                        tBEProfileSlot* entry = &Unknown290[index];
                        if ((entry->Unknown2 & 0x10) || (other->Unknown34 & 8)) {
                            if (!func_00151C90(other->BoltID, 0)) {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    } else if (wasEquipped || always) {
        tUnknownCharBolt* child = db->func_0014D558(UnknownBC0, boltID);
        int count = db->func_0014D4C8(UnknownBC0, boltID);
        for (int i = 0; i < count; i++, child++) {
            if (!func_00151C90(child->BoltID, 0)) {
                return 0;
            }
        }
    }
    if ((equip && !wasEquipped) || (!equip && wasEquipped)) {
        if (!func_00151EF0(boltID, equip)) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151EF0__13cBEProfileLibii);
#ifdef SKIP_ASM
int cBEProfileLib::func_00151EF0(int boltID, int equip)
{
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    int count = 0;
    tUnknownBoltRecord08* rule = db->func_0014DB40(UnknownBC0, boltID, equip, &count);
    tBEProfileSlot* slot = findSlot(boltID);
    for (int i = 0; i < count; i++, rule++) {
        if (rule->Unknown0A == -1) {
            continue;
        }
        if (rule->Unknown06 != -1) {
            if (findSlot(rule->Unknown06)->isEquipped() != (rule->Unknown05 != 0)) {
                continue;
            }
        }
        int otherID = rule->Unknown0A;
        tBEProfileSlot* other = getSlot(otherID);
        bool equipped = other->isEquipped();
        if (equipped != (rule->Unknown09 != 0) ||
            (!equipped && (db->getBolt(UnknownBC0, otherID)->Unknown34 & 8))) {
            if (other->Unknown0 == boltID) {
                if (rule->Unknown09) {
                    slot->Unknown2 |= 0x10;
                } else {
                    slot->Unknown2 &= ~0x10;
                }
            } else if (!func_00151C90(other->Unknown0, rule->Unknown09 != 0)) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001520E8__13cBEProfileLibPi);
#ifdef SKIP_ASM
int cBEProfileLib::func_001520E8(int* found)
{
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    int numBolts = db->func_0014D988(UnknownBC0);
    tUnknownCharBolt* bolt = db->func_0014D998(UnknownBC0);
    *found = 0;
    for (int i = 0; i < numBolts; i++, bolt++) {
        if (bolt->Unknown34 & 0x1000) {
            if (findSlot(bolt->BoltID)->Unknown2 & 0x10) {
                *found = 1;
                if (!func_00151EF0(bolt->BoltID, 1)) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001521F0__13cBEProfileLib);
#ifdef SKIP_ASM
int cBEProfileLib::func_001521F0()
{
    int result = 1;
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    tUnknownBoltRecord0C* defaults = db->func_0014DC50(UnknownBC0);
    int numDefaults = db->func_0014DC40(UnknownBC0);
    for (int i = 0; i < numDefaults; i++, defaults++) {
        tUnknownCharBolt* list[525];
        int count = db->func_0014D608(UnknownBC0, defaults->Unknown04, list, -1, 1);
        int j;
        for (j = 0; j < count; j++) {
            if ((findSlot(list[j]->BoltID)->Unknown2 & 0x10) && (list[j]->Unknown34 & 0x10)) {
                break;
            }
        }
        if (j == count) {
            if (!func_00151C90(defaults->Unknown06, 1)) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00152340__13cBEProfileLibi);
#ifdef SKIP_ASM
int cBEProfileLib::func_00152340(int id)
{
    return (getSlot(id)->Unknown2 & 0x10) > 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00152368__13cBEProfileLibii);
#ifdef SKIP_ASM
int cBEProfileLib::func_00152368(int id, int mask)
{
    return (~static_cast<unsigned short>(getSlot(id)->Unknown2) & mask) == 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", getScoreStats__16cBECharProfileDB13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
tBETrackScore* cBECharProfileDB::getScoreStats(eBELocationID location, eBEGameEvent event)
{
    int type = cBELibrary::getScoreType(location, event);
    return type != 26 ? &mScoreStats[type] : 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_001523E8__13cBEProfileLib9eBEPeakID);
#ifdef SKIP_ASM
#include "be/belibrary.h"

bool cBEProfileLib::func_001523E8(eBEPeakID peak)
{
    unsigned int masks[3] = { 0x64923, 0x18924C, 0x21A490 };
    return (mVisitLocFlags & masks[peak]) != 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", setLocationVisited__13cBEProfileLib13eBELocationIDb);
#ifdef SKIP_ASM
void cBEProfileLib::setLocationVisited(eBELocationID location, bool visited)
{
    unsigned int bit = 1 << location;
    if (visited) {
        mVisitLocFlags |= bit;
    } else {
        mVisitLocFlags &= ~bit;
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00152460__16cBECharProfileDB13eBELocationID12eBEGameEventUi);
#ifdef SKIP_ASM
bool cBECharProfileDB::func_00152460(eBELocationID location, eBEGameEvent event, unsigned int score)
{
    int type = cBELibrary::getScoreType(location, event);
    if (type == 26)
        return false;
    if (score == 0)
        return false;
    tBETrackScore* entry = &mScoreStats[type];
    if (entry->uiHighScore == 0) {
        entry->uiHighScore = score;
        return true;
    }
    switch (event) {
        case kGAMEEVENT_RACE:
        case kGAMEEVENT_RIVALTIME:
        case kGAMEEVENT_TIME_PEAK1:
        case kGAMEEVENT_TIME_PEAK2:
        case kGAMEEVENT_TIME_PEAK3:
        if (score < entry->uiHighScore) {
            entry->uiHighScore = score;
            return true;
        }
        break;
    default:
        if (entry->uiHighScore < score) {
            entry->uiHighScore = score;
            return true;
        }
        break;
    }
    return false;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00152528__16cBECharProfileDB13eBELocationID12eBEGameEventi);
#ifdef SKIP_ASM
bool cBECharProfileDB::func_00152528(eBELocationID location, eBEGameEvent event, int medal)
{
    if (medal != -1) {
        int type = cBELibrary::getScoreType(location, event);
        if (type != 26) {
            tBETrackScore* entry = &mScoreStats[type];
            entry->hasPlayed = 1;
            if (static_cast<unsigned int>(medal) < 2)
                entry->iNumGoldOrPlat++;
            if (entry->BestMedal != -1) {
                if (!(medal < entry->BestMedal))
                    return false;
                entry->BestMedal = medal;
                return true;
            }
            int peak = cBELibrary::locationDB[location].segmentID;
            if (event == kGAMEEVENT_RACE)
                UnknownBA0[peak].raceCount++;
            else if (static_cast<unsigned int>(event - 1) < 3)
                UnknownBA0[peak].scoreCount++;
            entry->BestMedal = medal;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_RODATA("be/bedbprofile", D_0045A7A8);

INCLUDE_RODATA("be/bedbprofile", D_0045A7C0);

