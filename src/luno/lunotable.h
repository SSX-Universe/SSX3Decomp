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
    cLunoTable* func_00224DD0(const cLunoTable& other);
    ~cLunoTable();
    cLunoTable& operator=(const cLunoTable& other);
    void constructTable(int size);
    void destroyTable();
    void emptyTable();
    void writeToReplayFrame(cBxReplayFrame* frame, const char* scriptBase) const;
    void readFromReplayFrame(cBxReplayFrame* frame, const char* scriptBase);
    const cLunoVar& get(const cLunoVar& index) const;
    void set(const cLunoVar& index, const cLunoVar& value);
    const cLunoVar& func_002250E0(unsigned int index) const;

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
    cLunoVar(int value)
    {
        Type = kLunoVarInt;
        *castInt() = value;
    }
    cLunoVar(float value)
    {
        Type = kLunoVarFloat;
        *castFloat() = value;
    }
    cLunoVar(unsigned int index)
    {
        Type = kLunoVarIndex;
        *castIndex() = index;
    }
    ~cLunoVar();
    cLunoVar operator+(const cLunoVar& other) const;
    // The value's address in each type; they return this.
    int* castInt() const;
    float* castFloat() const;
    unsigned int* castIndex() const;
    bool isFunc() const { return Type == kLunoVarFunc; }
    cLunoTable* castTable() const { return reinterpret_cast<cLunoTable*>(const_cast<cLunoVar*>(this)); }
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
    const cLunoVar& operator=(const cLunoVar& other)
    {
        remove();
        if (other.Type == kLunoVarTable) {
            *castTable() = *other.castTable();
        } else if (other.Type == kLunoVarFunc) {
            *castFunc() = other.asFunc();
        } else {
            Int = other.Int;
        }
        Type = other.Type;
        return *this;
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

// One argument of a script call: its position in the callee's argument struct and its value (PSP layout). Size 0x10.
class cLunoCArg {
public:
    /* 0x0 */ int Index;
    /* 0x4 */ cLunoVar Arg;

    // Copies the value to data, converting an int to a float where type asks for one (the PSP's cLunoVar::getData).
    void getData(char* data, eLunoVarType type) const
    {
        if (Arg.Type != type && type == kLunoVarFloat) {
            *reinterpret_cast<float*>(data) = static_cast<float>(Arg.Int);
        } else {
            *reinterpret_cast<int*>(data) = Arg.Int;
        }
    }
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
