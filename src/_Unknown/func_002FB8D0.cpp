#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/counternode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FB8D0", MakeCounterFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Counter behaviour.
luno::cLunoVar MakeCounterFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeCounterData sDefaults = tMakeCounterData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeCounterData data;
    tMakeCounterData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 7, params)) {
        return D_004C9098;
    }
    new ("Counter", 0x20000000, 0)
        cCounterNode(1, inst, params);
    return D_004C9098;
}
#endif
