#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/flexbridgenode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/MakeFlexBridgeFunc", MakeFlexBridgeFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its FlexBridge behaviour.
luno::cLunoVar MakeFlexBridgeFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeFlexBridgeData sDefaults = tMakeFlexBridgeData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarInt};
    tMakeFlexBridgeData data;
    tMakeFlexBridgeData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 5, params)) {
        return D_004C9098;
    }
    new ("FlexBridge", 0x20000000, 0)
        cFlexBridgeNode(1, inst, params);
    return D_004C9098;
}
#endif
