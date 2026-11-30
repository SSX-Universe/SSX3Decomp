#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/boostnode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FBEC8", MakeBoostFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Boost behaviour.
luno::cLunoVar MakeBoostFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeBoostData sDefaults = tMakeBoostData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tMakeBoostData data;
    tMakeBoostData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 8, params)) {
        return D_004C9098;
    }
    new ("Boost", 0x20000000, 0)
        cBoostNode(1, static_cast<tObjNodeType>(8), inst, params);
    return D_004C9098;
}
#endif
