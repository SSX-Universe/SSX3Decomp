#ifndef BE_BEDBBOLT_H
#define BE_BEDBBOLT_H

#include "common.h"

// The character bolt-on tables, from data/char/boltps2.dat. Neither the PSP build nor the July 17
// prototype's section headers name the class or its records. The prototype's assert strings in
// source/be/bedbbolt.h give mTotalNumCharBolts, mNumCharBolts, mpCharBolts and the getCharID/getBoltID
// accessors. The record members are named after SSX-Library's BoltHandler (GlitcherOG/SSX-Library), which reads the
// same file, where its names fit the PS2 uses; the others are descriptive.

// One character bolt-on. Size 0x38. Only the members used by decompiled code are declared.
struct tCharBolt {
    /* 0x00 */ signed char CharID;
    /* 0x01 */ signed char Variant; // descriptive: the model part variant (cFERider: setModelPartVariant)
    /* 0x02 */ char StoreID; // descriptive: the store that sells it (cFEStateCharEquip's mStoreNum); SSX-Library: UnlockCondition
    /* 0x03 */ char TextureType; // SSX-Library name
    /* 0x04 */ short BoltID;
    /* 0x06 */ short ParentBoltID; // -1 at the top of a chain, by its use
    /* 0x08 */ short GroupID; // descriptive (the July 17 assert's groupID); listGroupBolts matches it against a BoltID
    /* 0x0A */ char Unknown0A[2];
    /* 0x0C */ short ItemLimitWeight; // SSX-Library name
    /* 0x0E */ short Cost; // SSX-Library name; read through getCost
    /* 0x10 */ signed char PartSlot; // SSX-Library name: the model part the bolt-on draws in, or -1
    /* 0x11 */ signed char SpecialID; // SSX-Library name: a bolt-on effect kind, or -1 (50 and up: kinds k - 50 and k - 49)
    // Its two effect items, or -1 (cBoltOnFXInterface::assignCharBolts; SSX-Library SpecialID2 and SpecialID3).
    /* 0x12 */ signed char SpecialIDs[2];
    /* 0x14 */ const char* mName; // a string ID or a name
    /* 0x18 */ const char* ModelNames[4]; // by lod (SSX-Library ModelHigh, ModelMedium, ModelLow and ModelShadow)
    /* 0x28 */ const char* ModelPath; // SSX-Library name (cRider::populateMdlLoadList adds it to the model list)
    /* 0x2C */ const char* TexturePath; // SSX-Library name (cRider::populateTexLoadList adds it to the texture list)
    /* 0x30 */ const char* SmallIcon; // SSX-Library name
    /* 0x34 */ int Flags; // SSX-Library name

    // Descriptive accessors (no source names). Flag 0x40 marks a bolt-on that hideIllegalBoltOn scenes hide.
    // cRider::OnEndObjectUse needs them as inlines: their notes make its bolt loop too large for one interblock
    // scheduling region, as in retail.
    int getPart() { return PartSlot; }
    int getFlags() { return Flags; }
    int isIllegal() { return getFlags() & 0x40; }
    int getBoltID() { return BoltID; } // the name is in the prototype's assert strings
    // The cost, in tens when positive (no source name).
    int getCost() { return Cost > 0 ? Cost * 10 : Cost; }
};

// A record of the second table, an equip rule (SSX-Library: EquipLink, with these member names). Size 0xC.
struct tBEBoltRecordB {
    /* 0x0 */ signed char CharID;
    /* 0x1 */ signed char OnEquip; // which rules apply: on equipping or on removing the bolt
    /* 0x2 */ short BoltID; // the records of a character are sorted by it (findGroupRecords' group)
    /* 0x4 */ char Unknown04;
    /* 0x5 */ signed char ConditionEquipped;
    /* 0x6 */ short ConditionBoltID; // a bolt ID or -1
    /* 0x8 */ char Unknown08;
    /* 0x9 */ signed char TargetEquipped;
    /* 0xA */ short TargetBoltID; // a bolt ID or -1
};

// A record of the third and fourth tables (SSX-Library: NisModelPair, with a NIS and a race bolt ID, and
// DefaultOutfit, with a class and a bolt ID). Size 0x8.
struct tBEBoltRecordC {
    /* 0x0 */ signed char CharID;
    /* 0x1 */ char Unknown01[3];
    /* 0x4 */ short Unknown04;
    /* 0x6 */ short Unknown06; // a bolt ID
};

class cBEBoltDB {
public:
    cBEBoltDB();
    ~cBEBoltDB();
    void buildLookupTables(); // builds the lookup tables by bolt ID
    // Counts each character's bolts and notes where they start.
    void countCharBolts(); // descriptive name
    void readTables(); // reads the tables from the file
    void countTableBRecords();
    void countTableCRecords();
    void countTableDRecords();
    void setPartSlot(int charID, int boltID, int value); // descriptive name
    void setVariant(int charID, int boltID, int value); // descriptive name
    void setItemLimitWeight(int charID, int boltID, int value); // descriptive name
    void load(); // loads the tables
    void compactTables(); // compacts the tables to the bolts in use
    void equipFlaggedBolts();
    void purge(); // frees the tables
    int getBoltIndex(tCharBolt* bolt); // descriptive name
    tCharBolt* getChildBolts(int charID, int parentBoltID); // descriptive name
    int listGroupBolts(int charID, int key, tCharBolt** list, int depth, int all);
    tBEBoltRecordB* findGroupRecords(int charID, int group, int set, int* count);
    int getBoltIndex(int charID, int boltID); // the bolt's index, or -1
    // The bolt at an index, or 0 (no source names).
    tCharBolt* getBoltAt(int index)
    {
        if (index < 0)
            return 0;
        return &mpCharBolts[index];
    }
    tCharBolt* getBolt(int charID, int boltID) { return getBoltAt(getBoltIndex(charID, boltID)); }
    int getNumChildBolts(int charID, int parentBoltID); // descriptive name
    bool hasParentBolt(tCharBolt* bolt, int parentBoltID); // descriptive name
    int getNumCharBolts(int charID); // descriptive name
    tCharBolt* getCharBolts(int charID); // descriptive name
    tCharBolt* getFirstCharBolt(int charID);
    int getFirstBoltIndex(int charID);
    int getNumTableBRecords(int charID);
    int getNumGroupRecords(int charID, int group);
    tBEBoltRecordB* getGroupRecords(int charID, int group);
    tBEBoltRecordB* getGroupRecords(int charID, int group, int* count);
    int getNumTableCRecords(int charID);
    tBEBoltRecordC* getTableCRecords(int charID);
    int getNumTableDRecords(int charID);                   // records in mpDefaultOutfits
    tBEBoltRecordC* getTableDRecords(int charID); // the character's records in mpDefaultOutfits, or 0
    int listChildBolts(int charID, int key, tCharBolt** list, int depth, int all);

    // mpCharBolts, mTotalNumCharBolts and mNumCharBolts are July 17 names; the others are descriptive, in their
    // style (the tables after SSX-Library's record names).
    /* 0x000 */ char* mpFileData; // the loaded file, delete[]d with the tables
    /* 0x004 */ tCharBolt* mpCharBolts;
    /* 0x008 */ tBEBoltRecordB* mpEquipLinks;
    /* 0x00C */ tBEBoltRecordC* mpNisModelPairs;
    /* 0x010 */ tBEBoltRecordC* mpDefaultOutfits;
    /* 0x014 */ char* mpStrings; // the string table
    /* 0x018 */ char* mpLookupTables; // the block buildLookupTables allocates
    /* 0x01C */ int mTotalNumCharBolts;
    /* 0x020 */ int mTotalNumEquipLinks;
    /* 0x024 */ int mTotalNumNisModelPairs;
    /* 0x028 */ int mTotalNumDefaultOutfits;
    /* 0x02C */ int mNumCharBolts[30];
    /* 0x0A4 */ int mFirstCharBolt[30]; // first bolt of each character
    // By character and parent bolt ID: the number of child bolts and the first one's index.
    /* 0x11C */ short* mpNumChildBolts[30];
    /* 0x194 */ short* mpFirstChildBolt[30];
    // Per character, the count and first index of its records in each table.
    /* 0x20C */ int mNumEquipLinks[30];
    /* 0x284 */ int mFirstEquipLink[30];
    /* 0x2FC */ int mNumNisModelPairs[30];
    /* 0x374 */ int mFirstNisModelPair[30];
    /* 0x3EC */ int mNumDefaultOutfits[30];
    /* 0x464 */ int mFirstDefaultOutfit[30];
    /* 0x4DC */ short* PathEventsCur[30]; // by bolt ID: the bolt's index
};

// The tables' file name, "data/char/boltps2.dat" (small data; unnamed).
extern const char* kpBoltDBFilename;
// The memory tracker name of the file buffer, "BoltsFile".
extern const char D_0045A600[];
// The memory tracker name of the lookup tables.
extern const char D_0045A610[];
// The memory tracker name of the compacted tables.
extern const char D_0045A628[];

// The one bolt table (see docs/unnamed_symbols.md).
extern cBEBoltDB gBoltDB;

#endif /* BE_BEDBBOLT_H */
