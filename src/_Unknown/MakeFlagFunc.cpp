#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/flagnode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/MakeFlagFunc", MakeFlagFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Flag behaviour.
luno::cLunoVar MakeFlagFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeFlagData sDefaults = tMakeFlagData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarInt};
    tMakeFlagData data;
    tMakeFlagData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 10, params)) {
        return D_004C9098;
    }
    new ("Flag", 0x20000000, 0)
        cFlagNode(1, inst, params);
    return D_004C9098;
}
#endif
