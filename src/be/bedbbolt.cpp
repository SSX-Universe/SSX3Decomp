#include "common.h"
#include "be/bedbbolt.h"
#include "realmem.h"

INCLUDE_ASM("be/bedbbolt", func_0014BE70);

INCLUDE_ASM("be/bedbbolt", func_0014C068);

INCLUDE_ASM("be/bedbbolt", func_0014C2B0__14cUnknownBoltDB);
#ifdef SKIP_ASM
void cUnknownBoltDB::func_0014C2B0()
{
    int last = -1;
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        int charID = mpCharBolts[i].CharID;
        mNumCharBolts[charID]++;
        if (last != charID) {
            last = charID;
            Unknown0A4[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C320);

INCLUDE_ASM("be/bedbbolt", func_0014C3C8);

INCLUDE_ASM("be/bedbbolt", func_0014C488);

INCLUDE_ASM("be/bedbbolt", func_0014C548__14cUnknownBoltDBiii);
#ifdef SKIP_ASM
void cUnknownBoltDB::func_0014C548(int charID, int boltID, int value)
{
    mpCharBolts[func_0014D448(charID, boltID)].Unknown10 = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C590__14cUnknownBoltDBiii);
#ifdef SKIP_ASM
void cUnknownBoltDB::func_0014C590(int charID, int boltID, int value)
{
    mpCharBolts[func_0014D448(charID, boltID)].Unknown01 = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C5D8__14cUnknownBoltDBiii);
#ifdef SKIP_ASM
void cUnknownBoltDB::func_0014C5D8(int charID, int boltID, int value)
{
    mpCharBolts[func_0014D448(charID, boltID)].Unknown0C = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", __14cUnknownBoltDB);
#ifdef SKIP_ASM
cUnknownBoltDB::cUnknownBoltDB()
{
    Unknown000 = 0;
    mpCharBolts = 0;
    Unknown008 = 0;
    Unknown00C = 0;
    Unknown010 = 0;
    Unknown014 = 0;
    Unknown018 = 0;
    mTotalNumCharBolts = 0;
    Unknown020 = 0;
    Unknown024 = 0;
    Unknown028 = 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", _$_14cUnknownBoltDB);
#ifdef SKIP_ASM
cUnknownBoltDB::~cUnknownBoltDB()
{
    func_0014D240();
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C6A0__14cUnknownBoltDB);

INCLUDE_ASM("be/bedbbolt", func_0014C7A0);

INCLUDE_ASM("be/bedbbolt", func_0014D068__14cUnknownBoltDB);

INCLUDE_ASM("be/bedbbolt", func_0014D240__14cUnknownBoltDB);

INCLUDE_ASM("be/bedbbolt", func_0014D368);

INCLUDE_ASM("be/bedbbolt", func_0014D448__14cUnknownBoltDBii);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014D448(int charID, int boltID)
{
    if (Unknown4DC[charID] == 0) {
        int i = Unknown0A4[charID];
        int end = i + mNumCharBolts[charID];
        tUnknownCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; i++, bolt++) {
            if (bolt->BoltID == boltID) {
                return i;
            }
        }
        return -1;
    }
    return Unknown4DC[charID][boltID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014D4C8__14cUnknownBoltDBii);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014D4C8(int charID, int parentBoltID)
{
    if (Unknown11C[charID] == 0) {
        int count = 0;
        int i = Unknown0A4[charID];
        int end = i + mNumCharBolts[charID];
        tUnknownCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; bolt++, i++) {
            if (bolt->ParentBoltID == parentBoltID) {
                count++;
            } else if (parentBoltID < bolt->ParentBoltID) {
                break;
            }
        }
        return count;
    }
    return Unknown11C[charID][parentBoltID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014D558);

INCLUDE_ASM("be/bedbbolt", func_0014D608);

INCLUDE_ASM("be/bedbbolt", func_0014D7E8);

INCLUDE_ASM("be/bedbbolt", func_0014D908__14cUnknownBoltDBP16tUnknownCharBolti);
#ifdef SKIP_ASM
bool cUnknownBoltDB::func_0014D908(tUnknownCharBolt* bolt, int parentBoltID)
{
    if (bolt == 0) {
        return false;
    }
    if (bolt->ParentBoltID == parentBoltID) {
        return true;
    }
    if (bolt->ParentBoltID == -1) {
        return false;
    }
    int index = func_0014D448(bolt->CharID, bolt->ParentBoltID);
    tUnknownCharBolt* parent;
    if (index < 0) {
        parent = 0;
    } else {
        parent = &mpCharBolts[index];
    }
    return func_0014D908(parent, parentBoltID);
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014D988__14cUnknownBoltDBi);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014D988(int charID)
{
    return mNumCharBolts[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014D998__14cUnknownBoltDBi);
#ifdef SKIP_ASM
tUnknownCharBolt* cUnknownBoltDB::func_0014D998(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[Unknown0A4[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014D9D0__14cUnknownBoltDBi);
#ifdef SKIP_ASM
tUnknownCharBolt* cUnknownBoltDB::func_0014D9D0(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[Unknown0A4[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DA08__14cUnknownBoltDBi);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014DA08(int charID)
{
    return Unknown0A4[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DA18__14cUnknownBoltDBi);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014DA18(int charID)
{
    return Unknown20C[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DA28__14cUnknownBoltDBii);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014DA28(int charID, int group)
{
    if (Unknown20C[charID] <= 0) {
        return 0;
    }
    int count = 0;
    int first = Unknown284[charID];
    int end = first + Unknown20C[charID];
    for (int i = first; i < end; i++) {
        if (Unknown008[i].Unknown02 == group) {
            count++;
        } else if (group < Unknown008[i].Unknown02) {
            break;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DAA0__14cUnknownBoltDBii);
#ifdef SKIP_ASM
tUnknownBoltRecord08* cUnknownBoltDB::func_0014DAA0(int charID, int group)
{
    int count;
    return func_0014DAC0(charID, group, &count);
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DAC0__14cUnknownBoltDBiiPi);
#ifdef SKIP_ASM
tUnknownBoltRecord08* cUnknownBoltDB::func_0014DAC0(int charID, int group, int* count)
{
    *count = 0;
    int num = Unknown20C[charID];
    if (num <= 0) {
        return 0;
    }
    int first = Unknown284[charID];
    int end = first + num;
    tUnknownBoltRecord08* found = 0;
    for (int i = first; i < end; i++) {
        if (Unknown008[i].Unknown02 == group) {
            if (found == 0) {
                found = &Unknown008[i];
            }
            (*count)++;
        } else if (group < Unknown008[i].Unknown02) {
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DB40);

INCLUDE_ASM("be/bedbbolt", func_0014DC00__14cUnknownBoltDBi);
#ifdef SKIP_ASM
int cUnknownBoltDB::func_0014DC00(int charID)
{
    return Unknown2FC[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014DC10__14cUnknownBoltDBi);
#ifdef SKIP_ASM
tUnknownBoltRecord0C* cUnknownBoltDB::func_0014DC10(int charID)
{
    if (Unknown2FC[charID] > 0) {
        return &Unknown00C[Unknown374[charID]];
    }
    return 0;
}
#endif

