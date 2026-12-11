#include "common.h"
#include "be/bedbbolt.h"
#include "realmem.h"
#include "be/belibrary.h"
#include "be/beintbolt.h"
#include <string.h>
#include "be/beintplayer.h"
#include "be/be.h"
#include "bx/bx.h"
#include "bx/memman.h"
#include "filesys.h"

// This unit's .sdata. The bolt-on file's name is in the unplaced .rodata piece before this unit's.
extern char D_0045A5E8[]; // "data/char/boltps2.dat"
cBEInterface* cBEBoltInterface::instance = 0;
const char* kpBoltDBFilename = D_0045A5E8;

INCLUDE_ASM("be/bedbbolt", readTables__9cBEBoltDB);
#ifdef SKIP_ASM
// Reads the tables: the slot count, then each table behind its record count, then the strings, whose
// fields hold offsets one past their place in the string table.
void cBEBoltDB::readTables()
{
    int size = BXFILE_sizez(kpBoltDBFilename);
    Unknown000 = new (D_0045A600, 0, 0) char[size];
    FILE_loadatz(kpBoltDBFilename, Unknown000, size);
    gTotalNumBolts = *reinterpret_cast<int*>(Unknown000);
    mTotalNumCharBolts = *reinterpret_cast<int*>(Unknown000 + 4);
    int offset = 8;
    mpCharBolts = reinterpret_cast<tUnknownCharBolt*>(Unknown000 + offset);
    offset += mTotalNumCharBolts * sizeof(tUnknownCharBolt);
    Unknown020 = *reinterpret_cast<int*>(Unknown000 + offset);
    offset += 4;
    Unknown008 = reinterpret_cast<tBEBoltRecordB*>(Unknown000 + offset);
    offset += Unknown020 * sizeof(tBEBoltRecordB);
    Unknown024 = *reinterpret_cast<int*>(Unknown000 + offset);
    offset += 4;
    Unknown00C = reinterpret_cast<tBEBoltRecordC*>(Unknown000 + offset);
    offset += Unknown024 * sizeof(tBEBoltRecordC);
    Unknown028 = *reinterpret_cast<int*>(Unknown000 + offset);
    offset += 4;
    Unknown010 = reinterpret_cast<tBEBoltRecordC*>(Unknown000 + offset);
    offset += Unknown028 * sizeof(tBEBoltRecordC);
    offset += 4;
    Unknown014 = Unknown000 + offset;
    if (gTotalNumBolts & 1) {
        gTotalNumBolts++;
    }
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        if (mpCharBolts[i].mName) {
            mpCharBolts[i].mName = Unknown014 + (reinterpret_cast<int>(mpCharBolts[i].mName) - 1);
        }
        if (mpCharBolts[i].Unknown28) {
            mpCharBolts[i].Unknown28 = Unknown014 + (reinterpret_cast<int>(mpCharBolts[i].Unknown28) - 1);
        }
        if (mpCharBolts[i].Unknown2C) {
            mpCharBolts[i].Unknown2C = Unknown014 + (reinterpret_cast<int>(mpCharBolts[i].Unknown2C) - 1);
        }
        if (mpCharBolts[i].Unknown30) {
            mpCharBolts[i].Unknown30 = Unknown014 + (reinterpret_cast<int>(mpCharBolts[i].Unknown30) - 1);
        }
        for (int j = 0; j < 4; j++) {
            if (mpCharBolts[i].Unknown18[j]) {
                mpCharBolts[i].Unknown18[j] = Unknown014 + (reinterpret_cast<int>(mpCharBolts[i].Unknown18[j]) - 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", buildLookupTables__9cBEBoltDB);
#ifdef SKIP_ASM
// Builds each character's tables by bolt ID: the bolt's index, and under each parent the number of bolts and
// the first one's index.
void cBEBoltDB::buildLookupTables()
{
    int last = gTotalNumBolts; // no bolt ID reaches it
    Unknown018 = reinterpret_cast<char*>(new (D_0045A610, 0, 0) short[gTotalNumBolts * 90]);
    short* table = reinterpret_cast<short*>(Unknown018);
    for (int i = 0; i < 30; i++) {
        Unknown11C[i] = table;
        table += gTotalNumBolts;
    }
    for (int i = 0; i < 30; i++) {
        Unknown194[i] = table;
        table += gTotalNumBolts;
    }
    for (int i = 0; i < 30; i++) {
        PathEventsCur[i] = table;
        int count = gTotalNumBolts;
        table += count;
        MEM_fill(PathEventsCur[i], 0, count * sizeof(short));
    }
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        PathEventsCur[mpCharBolts[i].CharID][mpCharBolts[i].BoltID] = i;
    }
    for (int i = 0; i < 30; i++) {
        MEM_fill(Unknown194[i], 0, gTotalNumBolts * sizeof(short));
        MEM_fill(Unknown11C[i], 0, gTotalNumBolts * sizeof(short));
    }
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        int parent = mpCharBolts[i].ParentBoltID;
        int charID = mpCharBolts[i].CharID;
        if (parent != -1) {
            Unknown11C[charID][parent]++;
            if (last != parent) {
                last = parent;
                Unknown194[charID][parent] = i;
            }
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countCharBolts__9cBEBoltDB);
#ifdef SKIP_ASM
void cBEBoltDB::countCharBolts()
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

INCLUDE_ASM("be/bedbbolt", countTableBRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in Unknown008 and notes where they start.
void cBEBoltDB::countTableBRecords()
{
    int last = 30;
    MEM_fill(Unknown20C, 0, sizeof(Unknown20C));
    for (int i = 0; i < Unknown020; i++) {
        int charID = Unknown008[i].CharID;
        Unknown20C[charID]++;
        if (last != charID) {
            last = charID;
            Unknown284[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countTableCRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in Unknown00C and notes where they start.
void cBEBoltDB::countTableCRecords()
{
    int last = -1;
    MEM_fill(Unknown2FC, 0, sizeof(Unknown2FC));
    MEM_fill(Unknown374, 0, sizeof(Unknown374));
    for (int i = 0; i < Unknown024; i++) {
        int charID = Unknown00C[i].CharID;
        Unknown2FC[charID]++;
        if (last != charID) {
            last = charID;
            Unknown374[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countTableDRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in Unknown010 and notes where they start.
void cBEBoltDB::countTableDRecords()
{
    int last = -1;
    MEM_fill(Unknown3EC, 0, sizeof(Unknown3EC));
    MEM_fill(Unknown464, 0, sizeof(Unknown464));
    for (int i = 0; i < Unknown028; i++) {
        int charID = Unknown010[i].CharID;
        Unknown3EC[charID]++;
        if (last != charID) {
            last = charID;
            Unknown464[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C548__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C548(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].Unknown10 = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C590__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C590(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].Unknown01 = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C5D8__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C5D8(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].Unknown0C = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", __9cBEBoltDB);
#ifdef SKIP_ASM
cBEBoltDB::cBEBoltDB()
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

INCLUDE_ASM("be/bedbbolt", _$_9cBEBoltDB);
#ifdef SKIP_ASM
cBEBoltDB::~cBEBoltDB()
{
    purge();
}
#endif

INCLUDE_ASM("be/bedbbolt", load__9cBEBoltDB);
#ifdef SKIP_ASM
// Loads the tables; after a reload, marks each career's profile slots again.
void cBEBoltDB::load()
{
    if (Unknown010) {
        return;
    }
    bool firstLoad = mpCharBolts == 0;
    purge();
    readTables();
    countCharBolts();
    countTableBRecords();
    countTableCRecords();
    countTableDRecords();
    if (!firstLoad) {
        for (int profile = 0; profile < 3; profile++) {
            for (int character = 0; character < 10; character++) {
                cBEProfileLib& career = cBELibrary::getCareer(profile, character);
                int count = career.Unknown28C;
                for (int i = 0; i < count; i++) {
                    tBEProfileSlot* slot = &career.Unknown290[i];
                    if (slot->Unknown2 & 4) {
                        slot->Unknown2 |= 0x10;
                    } else {
                        slot->Unknown2 &= ~0x10;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", compactTables__9cBEBoltDB);
#ifdef SKIP_ASM
// The string bytes a kept bolt needs (its four strings, the texture and the model names; not its name).
#define BOLT_STRING_BYTES(bolt)                                     \
    {                                                               \
        int k;                                                      \
        for (k = 0; k < 4; k++) {                                   \
            if ((bolt)->Unknown18[k]) {                             \
                bytes += strlen((bolt)->Unknown18[k]) + 1;          \
            }                                                       \
        }                                                           \
        if ((bolt)->Unknown2C) {                                    \
            bytes += strlen((bolt)->Unknown2C) + 1;                 \
        }                                                           \
        if ((bolt)->Unknown28) {                                    \
            bytes += strlen((bolt)->Unknown28) + 1;                 \
        }                                                           \
    }

// The low bits of Unknown34 (bit 7: kept by compactTables).
struct tUnknownBoltFlags {
    int Low : 7;
    int Kept : 1;
};

// Bit 7 of the flags (the low byte of Unknown34): the bolt is kept.
static inline int isKept(tUnknownCharBolt* bolt)
{
    return reinterpret_cast<tUnknownBoltFlags*>(&bolt->Unknown34)->Kept;
}

// One flag test; a call, so the four tests below stay separate as in retail.
static inline int hasFlag(int flags, int bit)
{
    return flags & bit;
}

// Compacts the tables: keeps the bolts the two players' characters (and every character's third career) can
// use, copies them, their strings and the third table into one new block, and frees the old one.
void cBEBoltDB::compactTables()
{
    int bytes = 0;
    int keep = 0;
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int numRecords = Unknown024;
    int i;
    int charID2;
    int numOut;
    int j;
    int charID;
    int player;
    for (i = 0; i < mTotalNumCharBolts; i++) {
        mpCharBolts[i].Unknown34 &= ~0x80;
    }
    for (player = 0; player < 2; player++) {
        int id = players->getPlayerCheatCharID(player);
        if (!(id >= 10 && id < 30)) {
            id = players->getPlayerCharID(player);
        }
        if (id >= 0 && id < 10) {
            tUnknownCharBolt* bolt = getFirstCharBolt(id);
            int n = getNumCharBolts(id);
            cBEProfileLib& career = cBELibrary::getCareer(player, id);
            int j;
            for (j = 0; j < n; j++, bolt++) {
                int flags = bolt->Unknown34;
                if (flags & 0x80) {
                    continue;
                }
                tBEProfileSlot* slot = career.findSlot(bolt->BoltID);
                if (hasFlag(flags, 0x100) || hasFlag(flags, 0x200) || hasFlag(flags, 0x400) || hasFlag(flags, 0x800)) {
                    if (!(slot->Unknown2 & 0x10)) {
                        if (slot->Unknown2 & 2) {
                            continue;
                        }
                    }
                    if (bolt->mName) {
                        bytes += strlen(bolt->mName) + 1;
                    }
                    BOLT_STRING_BYTES(bolt);
                    keep++;
                    bolt->Unknown34 |= 0x80;
                } else if (slot->Unknown2 & 0x10) {
                    BOLT_STRING_BYTES(bolt);
                    keep++;
                    bolt->Unknown34 |= 0x80;
                }
            }
        } else if (id >= 10 && id < 30) {
            tUnknownCharBolt* bolt = getFirstCharBolt(id);
            int n = getNumCharBolts(id);
            int j;
            for (j = 0; j < n; j++, bolt++) {
                if (isKept(bolt)) {
                    continue;
                }
                BOLT_STRING_BYTES(bolt);
                keep++;
                bolt->Unknown34 |= 0x80;
            }
        }
    }
    for (charID = 0; charID < 10; charID++) {
        cBEProfileLib& career = cBELibrary::profileLib[2][charID];
        tUnknownCharBolt* bolt = getFirstCharBolt(charID);
        int n = getNumCharBolts(charID);
        int j;
        for (j = 0; j < n; j++, bolt++) {
            if (isKept(bolt)) {
                continue;
            }
            if (!(career.findSlot(bolt->BoltID)->Unknown2 & 0x10)) {
                continue;
            }
            BOLT_STRING_BYTES(bolt);
            keep++;
            bolt->Unknown34 |= 0x80;
        }
    }
    for (charID2 = 10; charID2 < 30; charID2++) {
        tUnknownCharBolt* bolt = getFirstCharBolt(charID2);
        int n = getNumCharBolts(charID2);
        int j;
        for (j = 0; j < n; j++, bolt++) {
            if (isKept(bolt)) {
                continue;
            }
            BOLT_STRING_BYTES(bolt);
            keep++;
            bolt->Unknown34 |= 0x80;
        }
    }
    tUnknownCharBolt* out =
        reinterpret_cast<tUnknownCharBolt*>(new (D_0045A628, 0, 0) char[keep * 0x38 + bytes + numRecords * 8]);
    tBEBoltRecordC* records = reinterpret_cast<tBEBoltRecordC*>(out + keep);
    char* strings = reinterpret_cast<char*>(records + numRecords);
    char* str = strings;
    numOut = 0;
    tUnknownCharBolt* bolt = mpCharBolts;
    for (j = 0; j < mTotalNumCharBolts; j++, bolt++) {
        if (!isKept(bolt)) {
            continue;
        }
        out[numOut] = *bolt;
        out[numOut].Unknown34 &= ~0x80;
        int flags = bolt->Unknown34;
        if (hasFlag(flags, 0x100) || hasFlag(flags, 0x200) || hasFlag(flags, 0x400) || hasFlag(flags, 0x800)) {
            if (bolt->mName) {
                strcpy(str, bolt->mName);
                out[numOut].mName = str;
                str += strlen(bolt->mName) + 1;
            }
        } else {
            out[numOut].mName = 0;
        }
        int k;
        for (k = 0; k < 4; k++) {
            if (bolt->Unknown18[k]) {
                strcpy(str, bolt->Unknown18[k]);
                out[numOut].Unknown18[k] = str;
                str += strlen(bolt->Unknown18[k]) + 1;
            }
        }
        if (bolt->Unknown2C) {
            strcpy(str, bolt->Unknown2C);
            out[numOut].Unknown2C = str;
            str += strlen(bolt->Unknown2C) + 1;
        }
        if (bolt->Unknown28) {
            strcpy(str, bolt->Unknown28);
            out[numOut].Unknown28 = str;
            str += strlen(bolt->Unknown28) + 1;
        }
        out[numOut].Unknown30 = 0;
        numOut++;
    }
    if (numRecords > 0) {
        MEM_copy(records, Unknown00C, Unknown024 * 8);
    }
    purge();
    Unknown000 = reinterpret_cast<char*>(out);
    mpCharBolts = out;
    mTotalNumCharBolts = keep;
    Unknown014 = strings;
    Unknown00C = records;
    Unknown024 = numRecords;
}

#undef BOLT_STRING_BYTES
#endif

INCLUDE_ASM("be/bedbbolt", equipFlaggedBolts__9cBEBoltDB);
#ifdef SKIP_ASM
// After a load: equips the slots flagged 4, the second bolt of each such pair in the third table, and bolt 4.
void cBEBoltDB::equipFlaggedBolts()
{
    for (int profile = 0; profile < 3; profile++) {
        for (int character = 0; character < 10; character++) {
            tBEBoltRecordC* records = getTableCRecords(character);
            int numRecords = getNumTableCRecords(character);
            cBEProfileLib& career = cBELibrary::getCareer(profile, character);
            int i;
            int count = career.getNumSlots();
            tBEProfileSlot* slot = career.getSlots();
            for (i = 0; i < count; i++, slot++) {
                if (slot->Unknown2 & 4) {
                    slot->Unknown2 |= 0x10;
                }
            }
            for (i = 0; i < numRecords; i++, records++) {
                tBEProfileSlot* owner = career.findSlot(records->Unknown04);
                if (owner->Unknown2 & 4) {
                    if (records->Unknown06 >= 0) {
                        career.findSlot(records->Unknown06)->Unknown2 |= 0x10;
                    }
                }
            }
            tBEProfileSlot* fixed = career.findSlot(4);
            fixed->Unknown2 |= 0x10;
        }
    }
    compactTables();
    countCharBolts();
    countTableBRecords();
    countTableCRecords();
    countTableDRecords();
}
#endif

INCLUDE_ASM("be/bedbbolt", purge__9cBEBoltDB);
#ifdef SKIP_ASM
// Frees the tables.
void cBEBoltDB::purge()
{
    if (Unknown000) {
        delete[] Unknown000;
    }
    Unknown000 = 0;
    mpCharBolts = 0;
    Unknown008 = 0;
    Unknown00C = 0;
    Unknown010 = 0;
    Unknown014 = 0;
    mTotalNumCharBolts = 0;
    Unknown020 = 0;
    Unknown024 = 0;
    Unknown028 = 0;
    MEM_fill(mNumCharBolts, 0, sizeof(mNumCharBolts));
    MEM_fill(Unknown0A4, 0, sizeof(Unknown0A4));
    MEM_fill(Unknown11C, 0, sizeof(Unknown11C));
    MEM_fill(Unknown194, 0, sizeof(Unknown194));
    MEM_fill(Unknown20C, 0, sizeof(Unknown20C));
    MEM_fill(Unknown284, 0, sizeof(Unknown284));
    MEM_fill(Unknown2FC, 0, sizeof(Unknown2FC));
    MEM_fill(Unknown374, 0, sizeof(Unknown374));
    MEM_fill(Unknown3EC, 0, sizeof(Unknown3EC));
    MEM_fill(Unknown464, 0, sizeof(Unknown464));
    MEM_fill(PathEventsCur, 0, sizeof(PathEventsCur));
    if (Unknown018) {
        delete[] Unknown018;
    }
    Unknown018 = 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getBoltIndex__9cBEBoltDBP16tUnknownCharBolt);
#ifdef SKIP_ASM
// The index of a bolt, which may be a copy of a table entry.
int cBEBoltDB::getBoltIndex(tUnknownCharBolt* bolt)
{
    tUnknownCharBolt* bolts = mpCharBolts;
    int index = bolt - bolts;
    if (index < 0 || index >= mTotalNumCharBolts) {
        int start = Unknown0A4[bolt->CharID];
        int end = start + mNumCharBolts[bolt->CharID];
        int i = start;
        if (i < end) {
            tUnknownCharBolt* other = &bolts[start];
            do {
                if (other->BoltID == bolt->BoltID && other->Unknown01 == bolt->Unknown01 &&
                    other->Unknown28 == bolt->Unknown28 && other->Unknown18[0] == bolt->Unknown18[0] &&
                    other->Unknown2C == bolt->Unknown2C) {
                    index = i;
                    goto done;
                }
                i++;
                other++;
            } while (i < end);
        }
        index = -1;
    }
done:
    return index;
}
#endif

INCLUDE_ASM("be/bedbbolt", getBoltIndex__9cBEBoltDBii);
#ifdef SKIP_ASM
int cBEBoltDB::getBoltIndex(int charID, int boltID)
{
    if (PathEventsCur[charID] == 0) {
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
    return PathEventsCur[charID][boltID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumChildBolts__9cBEBoltDBii);
#ifdef SKIP_ASM
int cBEBoltDB::getNumChildBolts(int charID, int parentBoltID)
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

INCLUDE_ASM("be/bedbbolt", getChildBolts__9cBEBoltDBii);
#ifdef SKIP_ASM
// The first bolt under a parent, or 0.
tUnknownCharBolt* cBEBoltDB::getChildBolts(int charID, int parentBoltID)
{
    if (parentBoltID == -1 || Unknown194[charID] == 0) {
        int i = Unknown0A4[charID];
        int end = i + mNumCharBolts[charID];
        tUnknownCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; i++, bolt++) {
            if (bolt->ParentBoltID == parentBoltID) {
                return bolt;
            }
        }
        return 0;
    }
    if (Unknown11C[charID][parentBoltID] <= 0) {
        return 0;
    }
    return &mpCharBolts[Unknown194[charID][parentBoltID]];
}
#endif

INCLUDE_ASM("be/bedbbolt", listChildBolts__9cBEBoltDBiiPP16tUnknownCharBoltii);
#ifdef SKIP_ASM
// Lists the bolts under the parent key, then, depth levels down, those under each of them.
int cBEBoltDB::listChildBolts(int charID, int key, tUnknownCharBolt** list, int depth, int all)
{
    int count = 0;
    if (key == -1 || Unknown11C[charID] == 0) {
        int i = Unknown0A4[charID];
        int end = i + mNumCharBolts[charID];
        tUnknownCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; i++, bolt++) {
            if (bolt->ParentBoltID == key) {
                *list++ = bolt;
                count++;
                if (depth && (!(bolt->Unknown34 & 0x20) || all)) {
                    int found = listChildBolts(charID, bolt->BoltID, list, depth - 1, all);
                    count += found;
                    list += found;
                }
            } else if (key < bolt->ParentBoltID) {
                break;
            }
        }
    } else {
        tUnknownCharBolt* bolt = getChildBolts(charID, key);
        int num = Unknown11C[charID][key];
        for (int j = 0; j < num; j++, bolt++) {
            *list++ = bolt;
            count++;
            if (depth && (!(bolt->Unknown34 & 0x20) || all)) {
                int found = listChildBolts(charID, bolt->BoltID, list, depth - 1, all);
                count += found;
                list += found;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/bedbbolt", listGroupBolts__9cBEBoltDBiiPP16tUnknownCharBoltii);
#ifdef SKIP_ASM
// Lists the bolts whose Unknown08 is key, then, depth levels down, those under each of them.
int cBEBoltDB::listGroupBolts(int charID, int key, tUnknownCharBolt** list, int depth, int all)
{
    int count = 0;
    int i = Unknown0A4[charID];
    int end = i + mNumCharBolts[charID];
    tUnknownCharBolt* bolt = &mpCharBolts[i];
    for (; i < end; i++, bolt++) {
        if (bolt->Unknown08 == key) {
            *list++ = bolt;
            count++;
            if (depth && (!(bolt->Unknown34 & 0x20) || all)) {
                int found = listGroupBolts(charID, bolt->BoltID, list, depth - 1, all);
                count += found;
                list += found;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/bedbbolt", hasParentBolt__9cBEBoltDBP16tUnknownCharBolti);
#ifdef SKIP_ASM
bool cBEBoltDB::hasParentBolt(tUnknownCharBolt* bolt, int parentBoltID)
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
    int index = getBoltIndex(bolt->CharID, bolt->ParentBoltID);
    tUnknownCharBolt* parent;
    if (index < 0) {
        parent = 0;
    } else {
        parent = &mpCharBolts[index];
    }
    return hasParentBolt(parent, parentBoltID);
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumCharBolts__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumCharBolts(int charID)
{
    return mNumCharBolts[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getCharBolts__9cBEBoltDBi);
#ifdef SKIP_ASM
tUnknownCharBolt* cBEBoltDB::getCharBolts(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[Unknown0A4[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getFirstCharBolt__9cBEBoltDBi);
#ifdef SKIP_ASM
tUnknownCharBolt* cBEBoltDB::getFirstCharBolt(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[Unknown0A4[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getFirstBoltIndex__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getFirstBoltIndex(int charID)
{
    return Unknown0A4[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumTableBRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumTableBRecords(int charID)
{
    return Unknown20C[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumGroupRecords__9cBEBoltDBii);
#ifdef SKIP_ASM
int cBEBoltDB::getNumGroupRecords(int charID, int group)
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

INCLUDE_ASM("be/bedbbolt", getGroupRecords__9cBEBoltDBii);
#ifdef SKIP_ASM
tBEBoltRecordB* cBEBoltDB::getGroupRecords(int charID, int group)
{
    int count;
    return getGroupRecords(charID, group, &count);
}
#endif

INCLUDE_ASM("be/bedbbolt", getGroupRecords__9cBEBoltDBiiPi);
#ifdef SKIP_ASM
tBEBoltRecordB* cBEBoltDB::getGroupRecords(int charID, int group, int* count)
{
    *count = 0;
    int num = Unknown20C[charID];
    if (num <= 0) {
        return 0;
    }
    int first = Unknown284[charID];
    int end = first + num;
    tBEBoltRecordB* found = 0;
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

INCLUDE_ASM("be/bedbbolt", findGroupRecords__9cBEBoltDBiiiPi);
#ifdef SKIP_ASM
// The first of a character's run of records in a group whose Unknown01 is set (or clear), and the run's length.
tBEBoltRecordB* cBEBoltDB::findGroupRecords(int charID, int group, int set, int* count)
{
    *count = 0;
    if (Unknown20C[charID] <= 0) {
        return 0;
    }
    tBEBoltRecordB* found = 0;
    for (int i = Unknown284[charID]; i < Unknown284[charID] + Unknown20C[charID]; i++) {
        tBEBoltRecordB* record = reinterpret_cast<tBEBoltRecordB*>(i * sizeof(tBEBoltRecordB) + reinterpret_cast<unsigned int>(Unknown008));
        if (record->Unknown02 == group) {
            if ((record->Unknown01 != 0) == set) {
                if (found == 0) {
                    found = record;
                }
                (*count)++;
            } else if (found) {
                break;
            }
        } else if (group < record->Unknown02) {
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumTableCRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumTableCRecords(int charID)
{
    return Unknown2FC[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getTableCRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
tBEBoltRecordC* cBEBoltDB::getTableCRecords(int charID)
{
    if (Unknown2FC[charID] > 0) {
        return &Unknown00C[Unknown374[charID]];
    }
    return 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumTableDRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumTableDRecords(int charID)
{
    return Unknown3EC[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getTableDRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
tBEBoltRecordC* cBEBoltDB::getTableDRecords(int charID)
{
    if (Unknown3EC[charID] > 0) {
        return &Unknown010[Unknown464[charID]];
    }
    return 0;
}
#endif

INCLUDE_RODATA("be/bedbbolt", D_0045A600);

INCLUDE_RODATA("be/bedbbolt", D_0045A610);

INCLUDE_RODATA("be/bedbbolt", D_0045A628);

