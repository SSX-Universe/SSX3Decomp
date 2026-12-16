#ifndef BE_BEDBBOLT_H
#define BE_BEDBBOLT_H

#include "common.h"

// The character bolt-on tables, from data/char/boltps2.dat. Neither the PSP build nor the July 17
// prototype's section headers name the class or its records. The prototype's assert strings in
// source/be/bedbbolt.h give mTotalNumCharBolts, mNumCharBolts, mpCharBolts and the getCharID/getBoltID
// accessors.

// One character bolt-on. Size 0x38. Only the members used by decompiled code are declared.
struct tCharBolt {
    /* 0x00 */ signed char CharID;
    /* 0x01 */ signed char Unknown01;
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ short BoltID;
    /* 0x06 */ short ParentBoltID; // -1 at the top of a chain, by its use
    /* 0x08 */ short Unknown08; // listGroupBolts matches it against a BoltID
    /* 0x0A */ char Unknown0A[2];
    /* 0x0C */ short Unknown0C;
    /* 0x0E */ short Unknown0E; // read through getUnknown0E
    /* 0x10 */ signed char Unknown10;
    /* 0x11 */ signed char Unknown11; // a bolt-on effect kind, or -1 (50 and up: kinds k - 50 and k - 49)
    /* 0x12 */ signed char Unknown12[2]; // its two effect items, or -1 (cBoltOnFXInterface::assignCharBolts)
    /* 0x14 */ const char* mName; // a string ID or a name
    /* 0x18 */ const char* Unknown18[4]; // strings, by the loader
    /* 0x28 */ const char* Unknown28; // the model file name (cRider::populateMdlLoadList adds it to the model list)
    /* 0x2C */ const char* Unknown2C; // the texture file name (cRider::populateTexLoadList adds it to the texture list)
    /* 0x30 */ const char* Unknown30; // a string
    /* 0x34 */ int Unknown34; // flags

    // Descriptive accessors (no source names). Unknown10 is the model part the bolt-on draws in, or -1;
    // flag 0x40 marks a bolt-on that hideIllegalBoltOn scenes hide. cRider::OnEndObjectUse needs them as
    // inlines: their notes make its bolt loop too large for one interblock scheduling region, as in retail.
    int getPart() { return Unknown10; }
    int getFlags() { return Unknown34; }
    int isIllegal() { return getFlags() & 0x40; }
    int getBoltID() { return BoltID; } // the name is in the prototype's assert strings
    // Unknown0E, in tens when positive (no source name).
    int getUnknown0E() { return Unknown0E > 0 ? Unknown0E * 10 : Unknown0E; }
};

// A record of the second table. Size 0xC.
struct tBEBoltRecordB {
    /* 0x0 */ signed char CharID;
    /* 0x1 */ signed char Unknown01;
    /* 0x2 */ short Unknown02; // the records of a character are sorted by it
    /* 0x4 */ char Unknown04;
    /* 0x5 */ signed char Unknown05;
    /* 0x6 */ short Unknown06; // a bolt ID or -1
    /* 0x8 */ char Unknown08;
    /* 0x9 */ signed char Unknown09;
    /* 0xA */ short Unknown0A; // a bolt ID or -1
};

// A record of the third and fourth tables. Size 0x8.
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
    void func_0014C548(int charID, int boltID, int value);
    void func_0014C590(int charID, int boltID, int value);
    void func_0014C5D8(int charID, int boltID, int value);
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
    int getNumTableDRecords(int charID);                   // records in Unknown010
    tBEBoltRecordC* getTableDRecords(int charID); // the character's records in Unknown010, or 0
    int listChildBolts(int charID, int key, tCharBolt** list, int depth, int all);

    /* 0x000 */ char* Unknown000; // delete[]d with the tables
    /* 0x004 */ tCharBolt* mpCharBolts;
    /* 0x008 */ tBEBoltRecordB* Unknown008;
    /* 0x00C */ tBEBoltRecordC* Unknown00C;
    /* 0x010 */ tBEBoltRecordC* Unknown010;
    /* 0x014 */ char* Unknown014; // the string table
    /* 0x018 */ char* Unknown018;
    /* 0x01C */ int mTotalNumCharBolts;
    /* 0x020 */ int Unknown020; // records in Unknown008
    /* 0x024 */ int Unknown024; // records in Unknown00C
    /* 0x028 */ int Unknown028; // records in Unknown010
    /* 0x02C */ int mNumCharBolts[30];
    /* 0x0A4 */ int Unknown0A4[30]; // first bolt of each character
    /* 0x11C */ short* Unknown11C[30];
    /* 0x194 */ short* Unknown194[30];
    /* 0x20C */ int Unknown20C[30]; // counts and first indices in Unknown008
    /* 0x284 */ int Unknown284[30];
    /* 0x2FC */ int Unknown2FC[30]; // counts and first indices in Unknown00C
    /* 0x374 */ int Unknown374[30];
    /* 0x3EC */ int Unknown3EC[30]; // counts and first indices in Unknown010
    /* 0x464 */ int Unknown464[30];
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
