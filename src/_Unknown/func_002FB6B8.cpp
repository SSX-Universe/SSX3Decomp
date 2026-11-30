#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/conveyornode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FB6B8", MakeConveyorFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Conveyor behaviour.
luno::cLunoVar MakeConveyorFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeConveyorData sDefaults = tMakeConveyorData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt,
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeConveyorData data;
    tMakeConveyorData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 15, params)) {
        return D_004C9098;
    }
    new ("Conveyor", 0x20000000, 0)
        cConveyorNode(1, inst, params);
    return D_004C9098;
}
#endif
