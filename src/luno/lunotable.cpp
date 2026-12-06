#include "common.h"
#include "bx/memman.h"
#include "luno/lunotable.h"
#include "luno/lunofunc.h"
#include "replay/frameptr.h"
#include "cfm_sav.h"

INCLUDE_ASM("luno/lunotable", writeToReplayFrame__CQ24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::writeToReplayFrame(cBxReplayFrame* frame, const char* base) const
{
    int offset = reinterpret_cast<const char*>(Chunk) - base;
    frame->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
    int funcNum = FuncNum;
    frame->write(reinterpret_cast<const char*>(&funcNum), sizeof(funcNum));
}
#endif

INCLUDE_ASM("luno/lunotable", readFromReplayFrame__Q24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::readFromReplayFrame(cBxReplayFrame* frame, const char* base)
{
    struct {
        int ChunkOffset;
        int FuncNum;
    } saved;
    frame->read(reinterpret_cast<char*>(&saved.ChunkOffset), sizeof(saved.ChunkOffset));
    Chunk = reinterpret_cast<const tChunkHeader*>(base + saved.ChunkOffset);
    frame->read(reinterpret_cast<char*>(&saved.FuncNum), sizeof(saved.FuncNum));
    FuncNum = saved.FuncNum;
}
#endif

INCLUDE_ASM("luno/lunotable", _$_Q24luno14cLunoTableData);
#ifdef SKIP_ASM
luno::cLunoTableData::~cLunoTableData()
{
    delete[] Entries;
}
#endif

INCLUDE_ASM("luno/lunotable", __Q24luno10cLunoTablei);
#ifdef SKIP_ASM
luno::cLunoTable::cLunoTable(int size)
{
    Data = 0;
    constructTable(size);
}
#endif

INCLUDE_ASM("luno/lunotable", func_00224DD0__Q24luno10cLunoTableRCQ24luno10cLunoTable);
#ifdef SKIP_ASM
// This is the copy constructor (tables share their data). It is written as a method that returns this
// because declaring the constructor changes the stack layout of cLunoVar::readFromReplayFrame.
luno::cLunoTable* luno::cLunoTable::func_00224DD0(const luno::cLunoTable& other)
{
    Data = other.Data;
    Data->RefCount++;
    return this;
}
#endif

INCLUDE_ASM("luno/lunotable", _$_Q24luno10cLunoTable);
#ifdef SKIP_ASM
// Tables share their data; the last reference frees it.
luno::cLunoTable::~cLunoTable()
{
    if (--Data->RefCount == 0) {
        destroyTable();
    }
}
#endif

INCLUDE_ASM("luno/lunotable", constructTable__Q24luno10cLunoTablei);
#ifdef SKIP_ASM
// Allocates the table's data and its entry array; the hash modulus is size - 1.
void luno::cLunoTable::constructTable(int size)
{
    Data = new ("LunoTable", 0xA0000000, 0) cLunoTableData;
    Data->Entries = new ("TableData", 0xA0000000, 0) cLunoTableEntry[size];
    Data->Modulus = size - 1;
    Data->RefCount = 1;
}
#endif

INCLUDE_ASM("luno/lunotable", destroyTable__Q24luno10cLunoTable);
#ifdef SKIP_ASM
void luno::cLunoTable::destroyTable()
{
    delete Data;
    Data = 0;
}
#endif

INCLUDE_ASM("luno/lunotable", emptyTable__Q24luno10cLunoTable);
#ifdef SKIP_ASM
void luno::cLunoTable::emptyTable()
{
    delete[] Data->Entries;
    Data->Entries = new ("TableData", 0xA0000000, 0) cLunoTableEntry[Data->Modulus + 1];
}
#endif

INCLUDE_ASM("luno/lunotable", __as__Q24luno10cLunoTableRCQ24luno10cLunoTable);
#ifdef SKIP_ASM
// Tables share their data by reference count; the old data goes when its last table lets go.
luno::cLunoTable& luno::cLunoTable::operator=(const luno::cLunoTable& other)
{
    if (Data != other.Data) {
        if (Data && --Data->RefCount == 0) {
            destroyTable();
        }
        Data = other.Data;
        Data->RefCount++;
    }
    return *this;
}
#endif

INCLUDE_ASM("luno/lunotable", func_002250E0__CQ24luno10cLunoTableUi);
#ifdef SKIP_ASM
// get for an index key: each entry is compared with a temporary index value.
const luno::cLunoVar& luno::cLunoTable::func_002250E0(unsigned int index) const
{
    const cLunoTableEntry* entry = &Data->Entries[index % Data->Modulus];
    if (entry->Value.Type != kLunoVarNil) {
        do {
            if (entry->Index == cLunoVar(index)) {
                return entry->Value;
            }
            entry = entry->Next;
        } while (entry);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("luno/lunotable", get__CQ24luno10cLunoTableRCQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Looks the key up in its hash bucket's chain; nil if it isn't there.
const luno::cLunoVar& luno::cLunoTable::get(const luno::cLunoVar& index) const
{
    const cLunoTableEntry* entry = &Data->Entries[static_cast<unsigned int>(index.Int) % Data->Modulus];
    if (entry->Value.Type != kLunoVarNil) {
        do {
            if (entry->Index == index) {
                return entry->Value;
            }
            entry = entry->Next;
        } while (entry);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("luno/lunotable", set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1);
#ifdef SKIP_ASM
// Stores value under index in the key's hash bucket chain; storing nil removes a chained entry.
// PARTIAL (94.18%): retail needs one fewer saved register (s0-s4); see docs/problematic_functions.md.
void luno::cLunoTable::set(const luno::cLunoVar& index, const luno::cLunoVar& value)
{
    if (index.Type != kLunoVarNil) {
        cLunoTableEntry* entry = &Data->Entries[static_cast<unsigned int>(index.Int) % Data->Modulus];
        if (entry->Value.Type == kLunoVarNil) {
            entry->Index = index;
            entry->Value = value;
        } else if (entry->Index == index) {
            entry->Value = value;
        } else {
            cLunoTableEntry* prev = entry;
            while ((entry = prev->Next) != 0) {
                if (entry->Index == index) {
                    entry->Value = value;
                    if (entry->Value.Type == kLunoVarNil) {
                        prev->Next = entry->Next;
                        delete entry;
                    }
                    return;
                }
                prev = entry;
            }
            if (value.Type != kLunoVarNil) {
                entry = new ("cLunoTableEntry", 0x20000000, 0) cLunoTableEntry;
                entry->Index = index;
                entry->Value = value;
                entry->Next = 0;
                prev->Next = entry;
            }
        }
    }
}
#endif

INCLUDE_ASM("luno/lunotable", writeToReplayFrame__CQ24luno10cLunoTableP14cBxReplayFramePCc);
#ifdef SKIP_ASM
// Saves the table's state, the number of entries in use, then each one's key and value.
void luno::cLunoTable::writeToReplayFrame(cBxReplayFrame* frame, const char* scriptBase) const
{
    frame->write(reinterpret_cast<const char*>(Data), 8); // cLunoTableDataState and RefCount
    int count = 0;
    cLunoTableEntry* entry = Data->Entries;
    for (int i = 0; i <= Data->Modulus; i++, entry++) {
        if (entry->Value.Type != kLunoVarNil) {
            count++;
        }
        for (cLunoTableEntry* next = entry->Next; next; next = next->Next) {
            if (next->Value.Type != kLunoVarNil) {
                count++;
            }
        }
    }
    frame->write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (count > 0) {
        cLunoTableEntry* used = Data->Entries;
        for (int i = 0; i <= Data->Modulus; i++) {
            cLunoVar& usedValue = used->Value;
            if (used->Value.Type != kLunoVarNil) {
                count--;
                used->Index.writeToReplayFrame(frame, scriptBase);
                usedValue.writeToReplayFrame(frame, scriptBase);
            }
            cLunoTableEntry* following = used + 1;
            for (cLunoTableEntry* next = used->Next; next; next = next->Next) {
                cLunoVar& nextValue = next->Value;
                if (next->Value.Type != kLunoVarNil) {
                    count--;
                    next->Index.writeToReplayFrame(frame, scriptBase);
                    nextValue.writeToReplayFrame(frame, scriptBase);
                }
            }
            used = following;
        }
    }
}
#endif

INCLUDE_ASM("luno/lunotable", readFromReplayFrame__Q24luno10cLunoTableP14cBxReplayFramePCc);
#ifdef SKIP_ASM
// Replaces the entries with the saved ones. The first 8 bytes of the table's data are saved as they are.
void luno::cLunoTable::readFromReplayFrame(cBxReplayFrame* frame, const char* scriptBase)
{
    delete[] Data->Entries;
    frame->read(reinterpret_cast<char*>(Data), 8);
    Data->Entries = new ("TableData", 0xA0000000, 0) cLunoTableEntry[Data->Modulus + 1];
    int count;
    frame->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        cLunoVar index;
        index.readFromReplayFrame(frame, scriptBase);
        cLunoVar value;
        value.readFromReplayFrame(frame, scriptBase);
        set(index, value);
    }
}
#endif

INCLUDE_ASM("luno/lunotable", _$_Q24luno8cLunoVar);
#ifdef SKIP_ASM
// Releases the table reference of a table value.
luno::cLunoVar::~cLunoVar()
{
    if (Type == kLunoVarTable) {
        ((cLunoTable*)&TableData)->~cLunoTable();
    }
    Type = kLunoVarNil;
}
#endif

INCLUDE_ASM("luno/lunotable", writeToReplayFrame__CQ24luno8cLunoVarP14cBxReplayFramePCc);
#ifdef SKIP_ASM
// Saves the type, then the value in the form that type needs.
void luno::cLunoVar::writeToReplayFrame(cBxReplayFrame* frame, const char* scriptBase) const
{
    frame->write(reinterpret_cast<const char*>(&Type), sizeof(Type));
    if (Type == kLunoVarFunc) {
        castFunc()->writeToReplayFrame(frame, scriptBase);
    } else if (Type == kLunoVarTable) {
        reinterpret_cast<const cLunoTable*>(this)->writeToReplayFrame(frame, scriptBase);
    } else {
        frame->write(reinterpret_cast<const char*>(this), sizeof(Int));
    }
}
#endif

INCLUDE_ASM("luno/lunotable", readFromReplayFrame__Q24luno8cLunoVarP14cBxReplayFramePCc);
#ifdef SKIP_ASM
// Reads a saved table into the value. It is a separate inline because retail puts the table in the same stack
// slot as the function temporary of the other branch, which a local in the method itself does not do. The
// original function name is not known.
static inline void readFromReplayFrame(luno::cLunoVar& value, cBxReplayFrame* frame, const char* scriptBase)
{
    luno::cLunoTable table(0x20);
    table.readFromReplayFrame(frame, scriptBase);
    value = table;
}

void luno::cLunoVar::readFromReplayFrame(cBxReplayFrame* frame, const char* scriptBase)
{
    int type;
    frame->read(reinterpret_cast<char*>(&type), sizeof(type));
    if (type == kLunoVarFunc) {
        cLunoFunc func;
        func.readFromReplayFrame(frame, scriptBase);
        *this = func;
    } else if (type == kLunoVarTable) {
        ::readFromReplayFrame(*this, frame, scriptBase);
    } else {
        Type = static_cast<eLunoVarType>(type);
        frame->read(reinterpret_cast<char*>(this), 4);
    }
}
#endif

#ifdef SKIP_ASM
const luno::cLunoVar D_004C9098;
#endif

INCLUDE_ASM("luno/lunotable", func_00225DE8);
#ifdef SKIP_ASM
// The static initialiser and destroyer, which GCC builds from cfm_sav.h's colours and D_004C9098. Its
// symbol and its two stubs (func_002267F0, func_00226810) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("luno/lunotable", init__Q24luno9cLunoFuncPCci);
#ifdef SKIP_ASM
void luno::cLunoFunc::init(const char* chunk, int funcNum)
{
    Chunk = reinterpret_cast<const tChunkHeader*>(chunk);
    FuncNum = funcNum;
}
#endif

INCLUDE_ASM("luno/lunotable", castInt__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
int* luno::cLunoVar::castInt() const
{
    return reinterpret_cast<int*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunotable", castFloat__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
float* luno::cLunoVar::castFloat() const
{
    return reinterpret_cast<float*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunotable", castIndex__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
unsigned int* luno::cLunoVar::castIndex() const
{
    return reinterpret_cast<unsigned int*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunotable", __pl__CQ24luno8cLunoVarRCQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Adds two numeric values; the sum takes the left value's type. Other types give nil.
luno::cLunoVar luno::cLunoVar::operator+(const luno::cLunoVar& other) const
{
    if (other.Type == Type) {
        if (Type == kLunoVarFloat) {
            return cLunoVar(Float + other.Float);
        } else if (Type == kLunoVarInt) {
            return cLunoVar(Int + other.Int);
        } else if (Type == kLunoVarIndex) {
            return cLunoVar(static_cast<unsigned int>(Int + other.Int));
        }
    } else if (Type == kLunoVarFloat && other.Type == kLunoVarInt) {
        return cLunoVar(Float + static_cast<float>(other.Int));
    } else if (Type == kLunoVarInt && other.Type == kLunoVarFloat) {
        return cLunoVar(Int + static_cast<int>(other.Float));
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("luno/lunotable", _$_Q24luno15cLunoTableEntry);
#ifdef SKIP_ASM
// Deleting an entry deletes the rest of its bucket chain.
luno::cLunoTableEntry::~cLunoTableEntry()
{
    delete Next;
}
#endif

INCLUDE_ASM("luno/lunotable", func_002267F0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_ASM("luno/lunotable", func_00226810);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$D$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("luno/lunotable", D_00479860);

INCLUDE_RODATA("luno/lunotable", D_00479870);

INCLUDE_RODATA("luno/lunotable", D_00479880);

INCLUDE_RODATA("luno/lunotable", _vt$Q24luno15cLunoTableEntry);

