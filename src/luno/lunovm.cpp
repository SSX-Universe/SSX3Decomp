#include "common.h"
#include "luno/lunovm.h"
#include "luno/lunofunc.h"
#include "luno/lunotable.h"
#include "bx/memman.h"

INCLUDE_ASM("luno/lunovm", func_002224A0);
#ifdef SKIP_ASM
extern "C" int func_002224A0()
{
    return 0;
}
#endif

INCLUDE_ASM("luno/lunovm", __Q24luno7cLunoVM);
#ifdef SKIP_ASM
// Registers is left unset here.
luno::cLunoVM::cLunoVM()
{
}
#endif

INCLUDE_ASM("luno/lunovm", func_002224B0__Fv);
#ifdef SKIP_ASM
void func_002224B0() {}
#endif

INCLUDE_ASM("luno/lunovm", run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Runs func with the table in register 0 and nil in register 1.
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& table, cLunoVar& result)
{
    const tChunkHeader* chunk = func.getChunk();
    const tUnknownLunoFunctionArea* functions = reinterpret_cast<const tUnknownLunoFunctionArea*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = table;
    Registers[1] = D_004C9098;
    execute(func, result);
}
#endif

INCLUDE_ASM("luno/lunovm", run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Runs func with the table in register 0 and arg in register 1.
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& table, const cLunoVar& arg, cLunoVar& result)
{
    const tChunkHeader* chunk = func.getChunk();
    const tUnknownLunoFunctionArea* functions = reinterpret_cast<const tUnknownLunoFunctionArea*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = table;
    Registers[1] = arg;
    execute(func, result);
}
#endif

INCLUDE_RODATA("luno/lunovm", D_00479780);

INCLUDE_RODATA("luno/lunovm", D_00479790);

INCLUDE_RODATA("luno/lunovm", D_004797A0);

INCLUDE_ASM("luno/lunovm", execute__Q24luno7cLunoVMRCQ24luno9cLunoFuncRQ24luno8cLunoVar);

