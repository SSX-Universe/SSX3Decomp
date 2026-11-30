#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/debouncenode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/MakeDebounceFunc", MakeDebounceFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Debounce behaviour.
luno::cLunoVar MakeDebounceFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeDebounceData sDefaults = tMakeDebounceData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeDebounceData data;
    tMakeDebounceData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 0, params)) {
        return D_004C9098;
    }
    new ("Debounce", 0x20000000, 0)
        cDebounceNode(1, inst, params, 0);
    return D_004C9098;
}
#endif
