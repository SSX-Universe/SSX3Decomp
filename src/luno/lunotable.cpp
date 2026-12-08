#include "common.h"
#include "bx/memman.h"
#include "luno/lunotable.h"
#include "replay/frameptr.h"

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

INCLUDE_RODATA("luno/lunotable", D_00479860);

INCLUDE_RODATA("luno/lunotable", D_00479870);

INCLUDE_RODATA("luno/lunotable", D_00479880);
