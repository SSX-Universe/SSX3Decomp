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
    mpFileData = new (D_0045A600, 0, 0) char[size];
    FILE_loadatz(kpBoltDBFilename, mpFileData, size);
    gTotalNumBolts = *reinterpret_cast<int*>(mpFileData);
    mTotalNumCharBolts = *reinterpret_cast<int*>(mpFileData + 4);
    int offset = 8;
    mpCharBolts = reinterpret_cast<tCharBolt*>(mpFileData + offset);
    offset += mTotalNumCharBolts * sizeof(tCharBolt);
    mTotalNumEquipLinks = *reinterpret_cast<int*>(mpFileData + offset);
    offset += 4;
    mpEquipLinks = reinterpret_cast<tBEBoltRecordB*>(mpFileData + offset);
    offset += mTotalNumEquipLinks * sizeof(tBEBoltRecordB);
    mTotalNumNisModelPairs = *reinterpret_cast<int*>(mpFileData + offset);
    offset += 4;
    mpNisModelPairs = reinterpret_cast<tBEBoltRecordC*>(mpFileData + offset);
    offset += mTotalNumNisModelPairs * sizeof(tBEBoltRecordC);
    mTotalNumDefaultOutfits = *reinterpret_cast<int*>(mpFileData + offset);
    offset += 4;
    mpDefaultOutfits = reinterpret_cast<tBEBoltRecordC*>(mpFileData + offset);
    offset += mTotalNumDefaultOutfits * sizeof(tBEBoltRecordC);
    offset += 4;
    mpStrings = mpFileData + offset;
    if (gTotalNumBolts & 1) {
        gTotalNumBolts++;
    }
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        if (mpCharBolts[i].mName) {
            mpCharBolts[i].mName = mpStrings + (reinterpret_cast<int>(mpCharBolts[i].mName) - 1);
        }
        if (mpCharBolts[i].ModelPath) {
            mpCharBolts[i].ModelPath = mpStrings + (reinterpret_cast<int>(mpCharBolts[i].ModelPath) - 1);
        }
        if (mpCharBolts[i].TexturePath) {
            mpCharBolts[i].TexturePath = mpStrings + (reinterpret_cast<int>(mpCharBolts[i].TexturePath) - 1);
        }
        if (mpCharBolts[i].SmallIcon) {
            mpCharBolts[i].SmallIcon = mpStrings + (reinterpret_cast<int>(mpCharBolts[i].SmallIcon) - 1);
        }
        for (int j = 0; j < 4; j++) {
            if (mpCharBolts[i].ModelNames[j]) {
                mpCharBolts[i].ModelNames[j] = mpStrings + (reinterpret_cast<int>(mpCharBolts[i].ModelNames[j]) - 1);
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
    mpLookupTables = reinterpret_cast<char*>(new (D_0045A610, 0, 0) short[gTotalNumBolts * 90]);
    short* table = reinterpret_cast<short*>(mpLookupTables);
    for (int i = 0; i < 30; i++) {
        mpNumChildBolts[i] = table;
        table += gTotalNumBolts;
    }
    for (int i = 0; i < 30; i++) {
        mpFirstChildBolt[i] = table;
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
        MEM_fill(mpFirstChildBolt[i], 0, gTotalNumBolts * sizeof(short));
        MEM_fill(mpNumChildBolts[i], 0, gTotalNumBolts * sizeof(short));
    }
    for (int i = 0; i < mTotalNumCharBolts; i++) {
        int parent = mpCharBolts[i].ParentBoltID;
        int charID = mpCharBolts[i].CharID;
        if (parent != -1) {
            mpNumChildBolts[charID][parent]++;
            if (last != parent) {
                last = parent;
                mpFirstChildBolt[charID][parent] = i;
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
            mFirstCharBolt[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countTableBRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in mpEquipLinks and notes where they start.
void cBEBoltDB::countTableBRecords()
{
    int last = 30;
    MEM_fill(mNumEquipLinks, 0, sizeof(mNumEquipLinks));
    for (int i = 0; i < mTotalNumEquipLinks; i++) {
        int charID = mpEquipLinks[i].CharID;
        mNumEquipLinks[charID]++;
        if (last != charID) {
            last = charID;
            mFirstEquipLink[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countTableCRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in mpNisModelPairs and notes where they start.
void cBEBoltDB::countTableCRecords()
{
    int last = -1;
    MEM_fill(mNumNisModelPairs, 0, sizeof(mNumNisModelPairs));
    MEM_fill(mFirstNisModelPair, 0, sizeof(mFirstNisModelPair));
    for (int i = 0; i < mTotalNumNisModelPairs; i++) {
        int charID = mpNisModelPairs[i].CharID;
        mNumNisModelPairs[charID]++;
        if (last != charID) {
            last = charID;
            mFirstNisModelPair[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", countTableDRecords__9cBEBoltDB);
#ifdef SKIP_ASM
// Counts each character's records in mpDefaultOutfits and notes where they start.
void cBEBoltDB::countTableDRecords()
{
    int last = -1;
    MEM_fill(mNumDefaultOutfits, 0, sizeof(mNumDefaultOutfits));
    MEM_fill(mFirstDefaultOutfit, 0, sizeof(mFirstDefaultOutfit));
    for (int i = 0; i < mTotalNumDefaultOutfits; i++) {
        int charID = mpDefaultOutfits[i].CharID;
        mNumDefaultOutfits[charID]++;
        if (last != charID) {
            last = charID;
            mFirstDefaultOutfit[charID] = i;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C548__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C548(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].PartSlot = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C590__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C590(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].Variant = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", func_0014C5D8__9cBEBoltDBiii);
#ifdef SKIP_ASM
void cBEBoltDB::func_0014C5D8(int charID, int boltID, int value)
{
    mpCharBolts[getBoltIndex(charID, boltID)].ItemLimitWeight = value;
}
#endif

INCLUDE_ASM("be/bedbbolt", __9cBEBoltDB);
#ifdef SKIP_ASM
cBEBoltDB::cBEBoltDB()
{
    mpFileData = 0;
    mpCharBolts = 0;
    mpEquipLinks = 0;
    mpNisModelPairs = 0;
    mpDefaultOutfits = 0;
    mpStrings = 0;
    mpLookupTables = 0;
    mTotalNumCharBolts = 0;
    mTotalNumEquipLinks = 0;
    mTotalNumNisModelPairs = 0;
    mTotalNumDefaultOutfits = 0;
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
    if (mpDefaultOutfits) {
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
                int count = career.mNumSlots;
                for (int i = 0; i < count; i++) {
                    tBEProfileSlot* slot = &career.mSlots[i];
                    if (slot->Flags & 4) {
                        slot->Flags |= 0x10;
                    } else {
                        slot->Flags &= ~0x10;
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
            if ((bolt)->ModelNames[k]) {                             \
                bytes += strlen((bolt)->ModelNames[k]) + 1;          \
            }                                                       \
        }                                                           \
        if ((bolt)->TexturePath) {                                    \
            bytes += strlen((bolt)->TexturePath) + 1;                 \
        }                                                           \
        if ((bolt)->ModelPath) {                                    \
            bytes += strlen((bolt)->ModelPath) + 1;                 \
        }                                                           \
    }

// The low bits of Flags (bit 7: kept by compactTables).
struct tBoltFlags {
    int Low : 7;
    int Kept : 1;
};

// Bit 7 of the flags (the low byte of Flags): the bolt is kept.
static inline int isKept(tCharBolt* bolt)
{
    return reinterpret_cast<tBoltFlags*>(&bolt->Flags)->Kept;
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
    int numRecords = mTotalNumNisModelPairs;
    int i;
    int charID2;
    int numOut;
    int j;
    int charID;
    for (i = 0; i < mTotalNumCharBolts; i++) {
        mpCharBolts[i].Flags &= ~0x80;
    }
    for (int player = 0; player < 2; player++) {
        int id = players->getPlayerCheatCharID(player);
        if (!(id >= 10 && id < 30)) {
            id = players->getPlayerCharID(player);
        }
        if (id >= 0 && id < 10) {
            tCharBolt* bolt = getFirstCharBolt(id);
            int n = getNumCharBolts(id);
            cBEProfileLib& career = cBELibrary::getCareer(player, id);
            int j;
            for (j = 0; j < n; j++, bolt++) {
                if (bolt->Flags & 0x80) {
                    continue;
                }
                tBEProfileSlot* slot = career.findSlot(bolt->BoltID);
                int flags = bolt->Flags;
                if (hasFlag(flags, 0x100) || hasFlag(flags, 0x200) || hasFlag(flags, 0x400) || hasFlag(flags, 0x800)) {
                    if (!(slot->Flags & 0x10)) {
                        if (slot->Flags & 2) {
                            continue;
                        }
                    }
                    if (bolt->mName) {
                        bytes += strlen(bolt->mName) + 1;
                    }
                    BOLT_STRING_BYTES(bolt);
                    keep++;
                    bolt->Flags |= 0x80;
                } else if (slot->Flags & 0x10) {
                    BOLT_STRING_BYTES(bolt);
                    keep++;
                    bolt->Flags |= 0x80;
                }
            }
        } else if (id >= 10 && id < 30) {
            tCharBolt* bolt = getFirstCharBolt(id);
            int n = getNumCharBolts(id);
            int j;
            for (j = 0; j < n; j++, bolt++) {
                if (isKept(bolt)) {
                    continue;
                }
                BOLT_STRING_BYTES(bolt);
                keep++;
                bolt->Flags |= 0x80;
            }
        }
    }
    for (charID = 0; charID < 10; charID++) {
        cBEProfileLib& career = cBELibrary::profileLib[2].charProfile[charID];
        tCharBolt* bolt = getFirstCharBolt(charID);
        int n = getNumCharBolts(charID);
        int j;
        for (j = 0; j < n; j++, bolt++) {
            if (isKept(bolt)) {
                continue;
            }
            if (!(career.findSlot(bolt->BoltID)->Flags & 0x10)) {
                continue;
            }
            BOLT_STRING_BYTES(bolt);
            keep++;
            bolt->Flags |= 0x80;
        }
    }
    for (charID2 = 10; charID2 < 30; charID2++) {
        tCharBolt* bolt = getFirstCharBolt(charID2);
        int n = getNumCharBolts(charID2);
        int j;
        for (j = 0; j < n; j++, bolt++) {
            if (isKept(bolt)) {
                continue;
            }
            BOLT_STRING_BYTES(bolt);
            keep++;
            bolt->Flags |= 0x80;
        }
    }
    tCharBolt* out =
        reinterpret_cast<tCharBolt*>(new (D_0045A628, 0, 0) char[keep * 0x38 + bytes + numRecords * 8]);
    tBEBoltRecordC* records = reinterpret_cast<tBEBoltRecordC*>(out + keep);
    char* strings = reinterpret_cast<char*>(records + numRecords);
    char* str = strings;
    numOut = 0;
    tCharBolt* bolt = mpCharBolts;
    for (j = 0; j < mTotalNumCharBolts; j++, bolt++) {
        if (!isKept(bolt)) {
            continue;
        }
        out[numOut] = *bolt;
        out[numOut].Flags &= ~0x80;
        int flags = bolt->Flags;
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
            if (bolt->ModelNames[k]) {
                strcpy(str, bolt->ModelNames[k]);
                out[numOut].ModelNames[k] = str;
                str += strlen(bolt->ModelNames[k]) + 1;
            }
        }
        if (bolt->TexturePath) {
            strcpy(str, bolt->TexturePath);
            out[numOut].TexturePath = str;
            str += strlen(bolt->TexturePath) + 1;
        }
        if (bolt->ModelPath) {
            strcpy(str, bolt->ModelPath);
            out[numOut].ModelPath = str;
            str += strlen(bolt->ModelPath) + 1;
        }
        out[numOut].SmallIcon = 0;
        numOut++;
    }
    if (numRecords > 0) {
        MEM_copy(records, mpNisModelPairs, mTotalNumNisModelPairs * 8);
    }
    purge();
    mpFileData = reinterpret_cast<char*>(out);
    mpCharBolts = out;
    mTotalNumCharBolts = keep;
    mpStrings = strings;
    mpNisModelPairs = records;
    mTotalNumNisModelPairs = numRecords;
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
                if (slot->Flags & 4) {
                    slot->Flags |= 0x10;
                }
            }
            for (i = 0; i < numRecords; i++, records++) {
                slot = career.findSlot(records->Unknown04);
                if (slot->Flags & 4) {
                    if (records->Unknown06 >= 0) {
                        career.findSlot(records->Unknown06)->Flags |= 0x10;
                    }
                }
            }
            slot = career.findSlot(4);
            slot->Flags |= 0x10;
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
    if (mpFileData) {
        delete[] mpFileData;
    }
    mpFileData = 0;
    mpCharBolts = 0;
    mpEquipLinks = 0;
    mpNisModelPairs = 0;
    mpDefaultOutfits = 0;
    mpStrings = 0;
    mTotalNumCharBolts = 0;
    mTotalNumEquipLinks = 0;
    mTotalNumNisModelPairs = 0;
    mTotalNumDefaultOutfits = 0;
    MEM_fill(mNumCharBolts, 0, sizeof(mNumCharBolts));
    MEM_fill(mFirstCharBolt, 0, sizeof(mFirstCharBolt));
    MEM_fill(mpNumChildBolts, 0, sizeof(mpNumChildBolts));
    MEM_fill(mpFirstChildBolt, 0, sizeof(mpFirstChildBolt));
    MEM_fill(mNumEquipLinks, 0, sizeof(mNumEquipLinks));
    MEM_fill(mFirstEquipLink, 0, sizeof(mFirstEquipLink));
    MEM_fill(mNumNisModelPairs, 0, sizeof(mNumNisModelPairs));
    MEM_fill(mFirstNisModelPair, 0, sizeof(mFirstNisModelPair));
    MEM_fill(mNumDefaultOutfits, 0, sizeof(mNumDefaultOutfits));
    MEM_fill(mFirstDefaultOutfit, 0, sizeof(mFirstDefaultOutfit));
    MEM_fill(PathEventsCur, 0, sizeof(PathEventsCur));
    if (mpLookupTables) {
        delete[] mpLookupTables;
    }
    mpLookupTables = 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getBoltIndex__9cBEBoltDBP9tCharBolt);
#ifdef SKIP_ASM
// The index in [start, end) of the table entry that bolt is a copy of, or -1 (structural helper, no PSP counterpart).
static inline int findBoltCopy(const tCharBolt* bolts, const tCharBolt* bolt, int start, int end)
{
    int i = start;
    if (i < end) {
        const tCharBolt* other = &bolts[start];
        do {
            if (other->BoltID == bolt->BoltID && other->Variant == bolt->Variant &&
                other->ModelPath == bolt->ModelPath && other->ModelNames[0] == bolt->ModelNames[0] &&
                other->TexturePath == bolt->TexturePath) {
                return i;
            }
            i++;
            other++;
        } while (i < end);
    }
    return -1;
}

// The index of a bolt, which may be a copy of a table entry.
int cBEBoltDB::getBoltIndex(tCharBolt* bolt)
{
    tCharBolt* bolts = mpCharBolts;
    int index = bolt - bolts;
    if (index < 0 || index >= mTotalNumCharBolts) {
        int start = mFirstCharBolt[bolt->CharID];
        index = findBoltCopy(bolts, bolt, start, start + mNumCharBolts[bolt->CharID]);
    }
    return index;
}
#endif

INCLUDE_ASM("be/bedbbolt", getBoltIndex__9cBEBoltDBii);
#ifdef SKIP_ASM
int cBEBoltDB::getBoltIndex(int charID, int boltID)
{
    if (PathEventsCur[charID] == 0) {
        int i = mFirstCharBolt[charID];
        int end = i + mNumCharBolts[charID];
        tCharBolt* bolt = &mpCharBolts[i];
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
    if (mpNumChildBolts[charID] == 0) {
        int count = 0;
        int i = mFirstCharBolt[charID];
        int end = i + mNumCharBolts[charID];
        tCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; bolt++, i++) {
            if (bolt->ParentBoltID == parentBoltID) {
                count++;
            } else if (parentBoltID < bolt->ParentBoltID) {
                break;
            }
        }
        return count;
    }
    return mpNumChildBolts[charID][parentBoltID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getChildBolts__9cBEBoltDBii);
#ifdef SKIP_ASM
// The first bolt under a parent, or 0.
tCharBolt* cBEBoltDB::getChildBolts(int charID, int parentBoltID)
{
    if (parentBoltID == -1 || mpFirstChildBolt[charID] == 0) {
        int i = mFirstCharBolt[charID];
        int end = i + mNumCharBolts[charID];
        tCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; i++, bolt++) {
            if (bolt->ParentBoltID == parentBoltID) {
                return bolt;
            }
        }
        return 0;
    }
    if (mpNumChildBolts[charID][parentBoltID] <= 0) {
        return 0;
    }
    return &mpCharBolts[mpFirstChildBolt[charID][parentBoltID]];
}
#endif

INCLUDE_ASM("be/bedbbolt", listChildBolts__9cBEBoltDBiiPP9tCharBoltii);
#ifdef SKIP_ASM
// Lists the bolts under the parent key, then, depth levels down, those under each of them.
int cBEBoltDB::listChildBolts(int charID, int key, tCharBolt** list, int depth, int all)
{
    int count = 0;
    if (key == -1 || mpNumChildBolts[charID] == 0) {
        int i = mFirstCharBolt[charID];
        int end = i + mNumCharBolts[charID];
        tCharBolt* bolt = &mpCharBolts[i];
        for (; i < end; i++, bolt++) {
            if (bolt->ParentBoltID == key) {
                *list++ = bolt;
                count++;
                if (depth && (!(bolt->Flags & 0x20) || all)) {
                    int found = listChildBolts(charID, bolt->BoltID, list, depth - 1, all);
                    count += found;
                    list += found;
                }
            } else if (key < bolt->ParentBoltID) {
                break;
            }
        }
    } else {
        tCharBolt* bolt = getChildBolts(charID, key);
        int num = mpNumChildBolts[charID][key];
        for (int j = 0; j < num; j++, bolt++) {
            *list++ = bolt;
            count++;
            if (depth && (!(bolt->Flags & 0x20) || all)) {
                int found = listChildBolts(charID, bolt->BoltID, list, depth - 1, all);
                count += found;
                list += found;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/bedbbolt", listGroupBolts__9cBEBoltDBiiPP9tCharBoltii);
#ifdef SKIP_ASM
// Lists the bolts whose GroupID is key, then, depth levels down, those under each of them.
int cBEBoltDB::listGroupBolts(int charID, int key, tCharBolt** list, int depth, int all)
{
    int count = 0;
    int i = mFirstCharBolt[charID];
    int end = i + mNumCharBolts[charID];
    tCharBolt* bolt = &mpCharBolts[i];
    for (; i < end; i++, bolt++) {
        if (bolt->GroupID == key) {
            *list++ = bolt;
            count++;
            if (depth && (!(bolt->Flags & 0x20) || all)) {
                int found = listGroupBolts(charID, bolt->BoltID, list, depth - 1, all);
                count += found;
                list += found;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/bedbbolt", hasParentBolt__9cBEBoltDBP9tCharBolti);
#ifdef SKIP_ASM
bool cBEBoltDB::hasParentBolt(tCharBolt* bolt, int parentBoltID)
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
    tCharBolt* parent;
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
tCharBolt* cBEBoltDB::getCharBolts(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[mFirstCharBolt[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getFirstCharBolt__9cBEBoltDBi);
#ifdef SKIP_ASM
tCharBolt* cBEBoltDB::getFirstCharBolt(int charID)
{
    return mNumCharBolts[charID] > 0 ? &mpCharBolts[mFirstCharBolt[charID]] : 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getFirstBoltIndex__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getFirstBoltIndex(int charID)
{
    return mFirstCharBolt[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumTableBRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumTableBRecords(int charID)
{
    return mNumEquipLinks[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumGroupRecords__9cBEBoltDBii);
#ifdef SKIP_ASM
int cBEBoltDB::getNumGroupRecords(int charID, int group)
{
    if (mNumEquipLinks[charID] <= 0) {
        return 0;
    }
    int count = 0;
    int first = mFirstEquipLink[charID];
    int end = first + mNumEquipLinks[charID];
    for (int i = first; i < end; i++) {
        if (mpEquipLinks[i].BoltID == group) {
            count++;
        } else if (group < mpEquipLinks[i].BoltID) {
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
    int num = mNumEquipLinks[charID];
    if (num <= 0) {
        return 0;
    }
    int first = mFirstEquipLink[charID];
    int end = first + num;
    tBEBoltRecordB* found = 0;
    for (int i = first; i < end; i++) {
        if (mpEquipLinks[i].BoltID == group) {
            if (found == 0) {
                found = &mpEquipLinks[i];
            }
            (*count)++;
        } else if (group < mpEquipLinks[i].BoltID) {
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("be/bedbbolt", findGroupRecords__9cBEBoltDBiiiPi);
#ifdef SKIP_ASM
// The first of a character's run of records in a group whose OnEquip is set (or clear), and the run's length.
tBEBoltRecordB* cBEBoltDB::findGroupRecords(int charID, int group, int set, int* count)
{
    *count = 0;
    if (mNumEquipLinks[charID] <= 0) {
        return 0;
    }
    tBEBoltRecordB* found = 0;
    for (int i = mFirstEquipLink[charID]; i < mFirstEquipLink[charID] + mNumEquipLinks[charID]; i++) {
        tBEBoltRecordB* record = reinterpret_cast<tBEBoltRecordB*>(i * sizeof(tBEBoltRecordB) + reinterpret_cast<unsigned int>(mpEquipLinks));
        if (record->BoltID == group) {
            if ((record->OnEquip != 0) == set) {
                if (found == 0) {
                    found = record;
                }
                (*count)++;
            } else if (found) {
                break;
            }
        } else if (group < record->BoltID) {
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
    return mNumNisModelPairs[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getTableCRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
tBEBoltRecordC* cBEBoltDB::getTableCRecords(int charID)
{
    if (mNumNisModelPairs[charID] > 0) {
        return &mpNisModelPairs[mFirstNisModelPair[charID]];
    }
    return 0;
}
#endif

INCLUDE_ASM("be/bedbbolt", getNumTableDRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
int cBEBoltDB::getNumTableDRecords(int charID)
{
    return mNumDefaultOutfits[charID];
}
#endif

INCLUDE_ASM("be/bedbbolt", getTableDRecords__9cBEBoltDBi);
#ifdef SKIP_ASM
tBEBoltRecordC* cBEBoltDB::getTableDRecords(int charID)
{
    if (mNumDefaultOutfits[charID] > 0) {
        return &mpDefaultOutfits[mFirstDefaultOutfit[charID]];
    }
    return 0;
}
#endif

INCLUDE_RODATA("be/bedbbolt", D_0045A600);

INCLUDE_RODATA("be/bedbbolt", D_0045A610);

INCLUDE_RODATA("be/bedbbolt", D_0045A628);

