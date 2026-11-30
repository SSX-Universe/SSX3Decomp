#include "common.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("_Unknown/MakeFenceFunc", MakeFenceFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Fence behaviour.
luno::cLunoVar MakeFenceFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeFenceData sDefaults = tMakeFenceData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat};
    tMakeFenceData data;
    tMakeFenceData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 9, params)) {
        return D_004C9098;
    }
    return D_004C9098;
}
#endif
