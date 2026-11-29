#ifndef LUNO_LUNOTABLE_H
#define LUNO_LUNOTABLE_H

#include "common.h"
#include "luno/lunofunc.h"

class cBxReplayFrame;

namespace luno {

class cLunoVar;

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
    void emptyTable();
    void writeToReplayFrame(cBxReplayFrame* frame, const char* scriptBase) const;
    void readFromReplayFrame(cBxReplayFrame* frame, const char* scriptBase);
    const cLunoVar& get(const cLunoVar& index) const;
    void set(const cLunoVar& index, const cLunoVar& value);

    /* 0x0 */ cLunoTableData* Data;
};

enum eLunoVarType {
    kLunoVarNil = 0,
    kLunoVarInt = 1,
    kLunoVarFloat = 2,
    kLunoVarIndex = 3,
    kLunoVarTable = 4,
    kLunoVarFunc = 5,
};

// A Luno script value. Size 0xC: the value (a table reference when the type is 4) at 0x0 and its type at 0x8.
class cLunoVar {
public:
    cLunoVar()
    {
        Type = kLunoVarNil;
        Int = 0;
    }
    cLunoVar(unsigned int index)
    {
        Type = kLunoVarIndex;
        *castIndex() = index;
    }
    ~cLunoVar();
    unsigned int* castIndex() const; // the value's address; returns this
    bool isFunc() const { return Type == kLunoVarFunc; }
    cLunoTable* castTable() { return reinterpret_cast<cLunoTable*>(this); }
    cLunoFunc* castFunc() const { return reinterpret_cast<cLunoFunc*>(const_cast<cLunoVar*>(this)); }
    const cLunoFunc& asFunc() const { return *castFunc(); }
    // Releases a table value and leaves the value nil.
    void remove()
    {
        if (Type == kLunoVarTable) {
            castTable()->~cLunoTable();
        }
        Type = kLunoVarNil;
        Int = 0;
    }
    const cLunoVar& operator=(const cLunoTable& table)
    {
        remove();
        *castTable() = table;
        Type = kLunoVarTable;
        return *this;
    }
    const cLunoVar& operator=(const cLunoFunc& func)
    {
        remove();
        *castFunc() = func;
        Type = kLunoVarFunc;
        return *this;
    }
    void writeToReplayFrame(cBxReplayFrame* frame, const char* scriptBase) const;
    // Reads a saved value; a script function's chunk is saved as its offset from scriptBase.
    void readFromReplayFrame(cBxReplayFrame* frame, const char* scriptBase);

    // Equality across the numeric types: an int compares with a float or an index by value.
    bool operator==(const cLunoVar& other) const
    {
        if (other.Type == Type) {
            return Int == other.Int;
        } else if (Type == kLunoVarFloat && other.Type == kLunoVarInt) {
            return Float == static_cast<float>(other.Int);
        } else if (Type == kLunoVarInt && other.Type == kLunoVarFloat) {
            return Int == static_cast<int>(other.Float);
        } else if (Type == kLunoVarIndex && other.Type == kLunoVarInt) {
            return Int == other.Int;
        }
        return false;
    }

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

// The nil value that a failed table lookup returns.
extern const luno::cLunoVar D_004C9098;

#endif /* LUNO_LUNOTABLE_H */
