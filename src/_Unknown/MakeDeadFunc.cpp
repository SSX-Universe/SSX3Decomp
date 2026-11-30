#include "common.h"
#include "wscript/wscriptargs.h"
#include "util/objectinterface.h"

INCLUDE_ASM("_Unknown/MakeDeadFunc", MakeDeadFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Dead behaviour.
luno::cLunoVar MakeDeadFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeDeadData sDefaults = tMakeDeadData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeDeadData data;
    tMakeDeadData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode == 0 || !checkActiveNode(inst->m_pActiveNode, 6, params)) {
        makeDead(inst, params);
    }
    return D_004C9098;
}
#endif
