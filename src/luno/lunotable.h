#ifndef LUNO_LUNOTABLE_H
#define LUNO_LUNOTABLE_H

#include "common.h"

namespace luno {

// A Luno script table. Only what decompiled code uses is declared.
// A table's shared, reference-counted storage. Only what decompiled code uses is declared.
class cLunoTableEntry;

class cLunoTableData {
public:
    cLunoTableData()
    {
        Entries = 0;
        RefCount = 0;
        Modulus = 0;
    }
    ~cLunoTableData();

    /* 0x00 */ char Unknown0[0x8]; // cLunoTableDataState
    /* 0x08 */ int RefCount;
    /* 0x0C */ int Modulus;
    /* 0x10 */ cLunoTableEntry* Entries;
};

class cLunoTable {
public:
    cLunoTable(int size);
    ~cLunoTable();
    cLunoTable& operator=(const cLunoTable& other);
    void constructTable(int size);
    void destroyTable();

    /* 0x0 */ cLunoTableData* Data;
};

enum eLunoVarType {
    kLunoVarNil = 0,
    kLunoVarTable = 4,
};

// A Luno script value. Size 0xC: the value (a table reference when the type is 4) at 0x0 and its type at 0x8.
class cLunoVar {
public:
    cLunoVar()
    {
        Type = kLunoVarNil;
        Int = 0;
    }
    ~cLunoVar();

    // A value of type table is a cLunoTable stored in place (a class with a constructor can't be a union member).
    /* 0x0 */ union {
        int Int;
        float Float;
        cLunoTableData* TableData;
    };
    /* 0x4 */ int Unknown4;
    /* 0x8 */ eLunoVarType Type;
};

// One key/value pair of a table, chained in its hash bucket. Size 0x20 (the PSP's has no vtable pointer).
class cLunoTableEntry {
public:
    cLunoTableEntry() { Next = 0; }
    virtual ~cLunoTableEntry();

    /* 0x00 */ cLunoVar Index;
    /* 0x0C */ cLunoVar Value;
    /* 0x18 */ cLunoTableEntry* Next;
    // vtable pointer at 0x1C
};

} // namespace luno

#endif /* LUNO_LUNOTABLE_H */
