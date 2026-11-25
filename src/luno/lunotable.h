#ifndef LUNO_LUNOTABLE_H
#define LUNO_LUNOTABLE_H

#include "common.h"

namespace luno {

// A Luno script table. Only what decompiled code uses is declared.
// A table's shared, reference-counted storage. Only what decompiled code uses is declared.
class cLunoTableData {
public:
    ~cLunoTableData();

    /* 0x0 */ char Unknown0[0x8]; // cLunoTableDataState
    /* 0x8 */ int RefCount;
};

class cLunoTable {
public:
    cLunoTable(int size);
    ~cLunoTable();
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

} // namespace luno

#endif /* LUNO_LUNOTABLE_H */
