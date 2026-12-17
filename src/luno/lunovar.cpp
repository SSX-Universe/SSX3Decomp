#include "common.h"
#include "bx/memman.h"
#include "luno/lunotable.h"
#include "luno/lunofunc.h"
#include "replay/frameptr.h"
#include "confman/cfm_sav.h"

INCLUDE_ASM("luno/lunovar", _$_Q24luno8cLunoVar);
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

INCLUDE_ASM("luno/lunovar", writeToReplayFrame__CQ24luno8cLunoVarP14cBxReplayFramePCc);
#ifdef SKIP_ASM
// Saves the type, then the value in the form that type needs.
void luno::cLunoVar::writeToReplayFrame(cBxReplayFrame* data, const char* base) const
{
    data->write(reinterpret_cast<const char*>(&Type), sizeof(Type));
    if (Type == kLunoVarFunc) {
        castFunc()->writeToReplayFrame(data, base);
    } else if (Type == kLunoVarTable) {
        reinterpret_cast<const cLunoTable*>(this)->writeToReplayFrame(data, base);
    } else {
        data->write(reinterpret_cast<const char*>(this), sizeof(Int));
    }
}
#endif

INCLUDE_ASM("luno/lunovar", readFromReplayFrame__Q24luno8cLunoVarP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoVar::readFromReplayFrame(cBxReplayFrame* data, const char* base)
{
    int type;
    data->read(reinterpret_cast<char*>(&type), sizeof(type));
    if (type == kLunoVarFunc) {
        cLunoFunc func;
        func.readFromReplayFrame(data, base);
        *this = func;
    } else if (type == kLunoVarTable) {
        cLunoTable table(0x20);
        table.readFromReplayFrame(data, base);
        *this = table;
    } else {
        Type = static_cast<eLunoVarType>(type);
        data->read(reinterpret_cast<char*>(this), 4);
    }
}
#endif

#ifdef SKIP_ASM
namespace luno {
const cLunoVar gLunoNil;
}
#endif

INCLUDE_ASM("luno/lunovar", func_00225DE8);
#ifdef SKIP_ASM
// The static initialiser and destroyer, which GCC builds from cfm_sav.h's colours and gLunoNil. Its
// symbol and its two stubs (func_002267F0, func_00226810) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("luno/lunovar", init__Q24luno9cLunoFuncPCci);
#ifdef SKIP_ASM
void luno::cLunoFunc::init(const char* data, int funcNum)
{
    Chunk = reinterpret_cast<const tChunkHeader*>(data);
    FuncNum = funcNum;
}
#endif

INCLUDE_ASM("luno/lunovar", castInt__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
int* luno::cLunoVar::castInt() const
{
    return reinterpret_cast<int*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunovar", castFloat__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
float* luno::cLunoVar::castFloat() const
{
    return reinterpret_cast<float*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunovar", castIndex__CQ24luno8cLunoVar);
#ifdef SKIP_ASM
unsigned int* luno::cLunoVar::castIndex() const
{
    return reinterpret_cast<unsigned int*>(const_cast<luno::cLunoVar*>(this));
}
#endif

INCLUDE_ASM("luno/lunovar", __pl__CQ24luno8cLunoVarRCQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Adds two numeric values; the sum takes the left value's type. Other types give nil.
luno::cLunoVar luno::cLunoVar::operator+(const luno::cLunoVar& a) const
{
    if (a.Type == Type) {
        if (Type == kLunoVarFloat) {
            return cLunoVar(Float + a.Float);
        } else if (Type == kLunoVarInt) {
            return cLunoVar(Int + a.Int);
        } else if (Type == kLunoVarIndex) {
            return cLunoVar(static_cast<unsigned int>(Int + a.Int));
        }
    } else if (Type == kLunoVarFloat && a.Type == kLunoVarInt) {
        return cLunoVar(Float + static_cast<float>(a.Int));
    } else if (Type == kLunoVarInt && a.Type == kLunoVarFloat) {
        return cLunoVar(Int + static_cast<int>(a.Float));
    }
    return gLunoNil;
}
#endif

INCLUDE_ASM("luno/lunovar", _$_Q24luno15cLunoTableEntry);
#ifdef SKIP_ASM
// Deleting an entry deletes the rest of its bucket chain.
luno::cLunoTableEntry::~cLunoTableEntry()
{
    delete Next;
}
#endif

INCLUDE_ASM("luno/lunovar", func_002267F0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_ASM("luno/lunovar", func_00226810);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$D$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("luno/lunovar", _vt$Q24luno15cLunoTableEntry);
